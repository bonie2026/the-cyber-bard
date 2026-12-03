#!/usr/bin/env python3
"""
Poetic Machine —— 手机说一个词，机器用代码写一首诗，翻点屏一块一块翻出来

    手机（网页 + 键盘语音输入）──热点 WiFi── 电脑（本程序）──USB── Pico ── 翻点屏

使用：
  1. Pico 上跑 brightdot_scatter.ino（支持 T 命令显示文字）
  2. 关掉 Arduino IDE 的串口监视器，停掉 scatter_bridge.py
  3. 电脑和手机在同一个热点里（电脑连手机的热点）
  4. 运行：  python3 poem_server.py
  5. 手机浏览器打开终端里显示的地址，例如 http://172.20.10.3:8000
  6. 点输入框，用键盘上的 🎤 说一个英文词，按"write"

只需要 pyserial（之前已经装过）：pip3 install pyserial
测试模式（不接 Pico，只在终端打印）：python3 poem_server.py --test
"""

import glob
import json
import random
import re
import socket
import subprocess
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

# ================== 可以调整的设置 ==================
PORT = 8000
MAX_CHARS = 5          # 屏幕一次能放下几个字符（0xA7 字体实测 HELLO 能完整显示）
CHUNK_SECONDS = 1.8    # 每一块停留多久（翻点屏翻一次要 1~2 秒）
WORD_SECONDS = 4.0     # 观众的词停留多久（高潮）
END_PAUSE = 5.0        # 一首诗结束后停多久

SPEAK_TRANSLATION = False   # True = 写完后电脑用语音念出人话翻译（macOS say）
VOICE = "Samantha"

DISPLAY_MODE = "words"  # "words" = 屏幕只显示每行里有意义的词（推荐）
                        # "code"  = 屏幕逐块显示完整代码（字符太碎，不推荐）

IDLE_TEXT = "?"        # 等待时屏幕显示
THINK_TEXT = "{}"      # 开始写之前短暂显示

# 屏幕显示不了的符号，换成能显示的写法（测试后按实际情况调整）
SYMBOL_REPLACE = {
    "|": "or",
    "^": "xor",
}
# ===================================================


# ---------------- 规则写诗 ----------------
# 每种"骨架"是一首诗的结构 + 对应的人话翻译。{w} 是观众的词，其余从词库里随机挑。
VERBS = {  # 代码里的动词 : 翻译里的说法（都 ≤5 个字母，屏幕能完整显示）
    "wait": "wait", "stay": "stay", "hold": "hold on", "fall": "fall",
    "hide": "hide", "keep": "keep it", "sing": "sing", "rest": "rest",
    "fade": "fade", "glow": "glow", "sink": "sink", "burn": "burn", "cry": "cry",
    "sleep": "sleep", "dream": "dream", "drift": "drift", "break": "break",
    "leave": "leave", "carry": "carry it", "float": "float",
}
NOUNS = {
    "you": "you", "home": "home", "sea": "the sea", "dusk": "the dusk",
    "time": "time", "moon": "the moon", "name": "your name", "void": "the void",
    "dawn": "the dawn", "sky": "the sky", "dark": "the dark",
    "night": "the night", "light": "the light", "stone": "a stone",
    "ghost": "a ghost", "river": "the river", "heart": "the heart",
}
VALUES = {"null": "nothing", "true": "true", "false": "false", "0": "zero", "1": "one"}

SKELETONS = [
    ("while ({w}) {{\n  {v1}();\n}}\nreturn {n1};",
     "As long as there is {w}, I {tv1}, and then I give back {tn1}."),
    ("if ({w} == {val}) {{\n  {v1}();\n}} else {{\n  {v2}({w});\n}}",
     "If {w} is {tval}, I {tv1}; otherwise I {tv2} {w}."),
    ("let {n1} = {w};\nwhile ({n1}) {{\n  {v1}();\n}}",
     "{Tn1} becomes {w}, and while it lasts, I {tv1}."),
    ("for (me in {w}) {{\n  {v1}(me);\n}}\nreturn {val};",
     "Inside {w}, I {tv1}, again and again, until I am {tval}."),
    ("{w}.open();\n{n1}.enter();\n{w}.close();\n// no one saw",
     "{w} opened, {tn1} came in, {w} closed, and no one noticed."),
    ("try {{\n  {v1}({w});\n}} catch ({n1}) {{\n  {v2}();\n}}",
     "I try to {tv1} {w}; when {tn1} gets in the way, I {tv2}."),
    ("do {{\n  {v1}();\n}} while ({w} != {n1});",
     "I {tv1}, again and again, until {w} becomes {tn1}."),
    ("if (!{w}) {{\n  return {n1};\n}}\n{v1}({w});",
     "Without {w}, all that is left is {tn1}; with it, I {tv1}."),
    ("var {w} = {n1} + {n2};\n{v1}({w});\nreturn {val};",
     "{w} is {tn1} and {tn2} together; I {tv1} it, and nothing comes back."),
    ("while (true) {{\n  if ({w}) break;\n  {v1}();\n}}",
     "I {tv1} forever, and only {w} can make me stop."),
]


def write_poem(word):
    code_t, tr_t = random.choice(SKELETONS)
    v1, v2 = random.sample(list(VERBS), 2)
    n1, n2 = random.sample(list(NOUNS), 2)
    val = random.choice(list(VALUES))
    fill = dict(w=word, v1=v1, v2=v2, n1=n1, n2=n2, val=val,
                tv1=VERBS[v1], tv2=VERBS[v2], tn1=NOUNS[n1], tn2=NOUNS[n2],
                Tn1=NOUNS[n1].capitalize(), tval=VALUES[val])
    translation = tr_t.format(**fill)
    return code_t.format(**fill), translation[0].upper() + translation[1:]


# ---------------- 切块 ----------------
TOKEN_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|\d+|==|!=|<=|>=|&&|\+\+|\S")


def clean(code):
    for bad, good in SYMBOL_REPLACE.items():
        code = code.replace(bad, f" {good} ")
    return code


def to_chunks(code, word, max_chars=MAX_CHARS):
    """把代码诗切成屏幕放得下的小块：[(文字, 是否观众的词), ...]"""
    chunks = []
    for line in clean(code).splitlines():
        buf = ""
        for tok in TOKEN_RE.findall(line):
            is_word = tok.lower() == word.lower()
            is_symbol = not re.match(r"[A-Za-z0-9_]", tok)
            if is_symbol and buf and len(buf) + len(tok) <= max_chars:
                buf += tok                       # 符号尽量和前一块拼在一起，如 "ait" + "();"
                continue
            if buf:
                chunks.append((buf, False))
                buf = ""
            if is_word:
                for i in range(0, len(tok), max_chars):
                    chunks.append((tok[i:i + max_chars], True))
            elif len(tok) > max_chars:
                parts = [tok[i:i + max_chars] for i in range(0, len(tok), max_chars)]
                chunks.extend((p, False) for p in parts[:-1])
                buf = parts[-1]
            else:
                buf = tok
        if buf:
            chunks.append((buf, False))
    return chunks


def to_word_chunks(code, word, max_chars=MAX_CHARS):
    """只挑出诗里"人能读懂"的词：观众的词 + 词库里的动词/名词 + me/you。
    完整代码放在手机网页上，屏幕只念出这些词。"""
    keep = set(VERBS) | set(NOUNS) | {"me", "you"}
    chunks = []
    for tok in re.findall(r"[A-Za-z_]+", code):
        low = tok.lower()
        if low == word.lower():
            for i in range(0, len(tok), max_chars):     # 太长的词分几次翻
                chunks.append((tok[i:i + max_chars], True))
        elif low in keep:
            chunks.append((tok[:max_chars], False))
    # 去掉连续重复的词（比如 "me me"）
    out = []
    for c in chunks:
        if not out or out[-1][0].lower() != c[0].lower():
            out.append(c)
    return out


# ---------------- 屏幕 ----------------
def find_port():
    ports = sorted(glob.glob("/dev/cu.usbmodem*") + glob.glob("/dev/ttyACM*"))
    return ports[0] if ports else None


class Panel:
    def __init__(self, port=None):
        import serial
        port = port or find_port()
        if not port:
            sys.exit("找不到 Pico 的串口，请确认 USB 已插好，或者手动指定，例如：\n"
                     "  python3 poem_server.py /dev/cu.usbmodem21201")
        print(f"连接 Pico: {port}")
        self.ser = serial.Serial(port, 115200, timeout=0)
        time.sleep(2)

    def show(self, text):
        self.ser.write(f"T{text}\n".encode("ascii", errors="replace"))
        try:
            self.ser.read(self.ser.in_waiting or 1)
        except Exception:
            pass


class FakePanel:
    def show(self, text):
        print(f"   [屏幕] {text}")


# ---------------- 表演（后台线程） ----------------
state = {"busy": False, "word": "", "code": "", "translation": "",
         "chunks": [], "index": -1, "queue": []}
lock = threading.Lock()


def speak(text):
    if SPEAK_TRANSLATION and text:
        try:
            subprocess.run(["say", "-v", VOICE, text], check=False)
        except FileNotFoundError:
            pass


def performer(panel):
    panel.show(IDLE_TEXT)
    while True:
        with lock:
            word = state["queue"].pop(0) if state["queue"] else None
        if not word:
            time.sleep(0.2)
            continue

        code, translation = write_poem(word)
        chunks = (to_word_chunks if DISPLAY_MODE == "words" else to_chunks)(code, word)
        with lock:
            state.update(busy=True, word=word, code=code, translation=translation,
                         chunks=[[c, w] for c, w in chunks], index=-1)
        print(f"\n✏️  {word}\n{code}\n（{translation}）")

        panel.show(THINK_TEXT)
        time.sleep(CHUNK_SECONDS)
        for i, (text, is_word) in enumerate(chunks):
            with lock:
                state["index"] = i
            panel.show(text)
            time.sleep(WORD_SECONDS if is_word else CHUNK_SECONDS)
        with lock:
            state["index"] = len(chunks)
        speak(translation)
        time.sleep(END_PAUSE)
        panel.show(IDLE_TEXT)
        with lock:
            state["busy"] = False


# ---------------- 手机网页 ----------------
PAGE = """<!DOCTYPE html>
<html lang="en"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Poetic Machine</title>
<style>
  body { margin:0; min-height:100vh; background:#111; color:#e8f55a;
         font-family: Menlo, Consolas, monospace; display:flex; flex-direction:column;
         align-items:center; padding:28px 18px; box-sizing:border-box; }
  h1 { font-size:20px; font-weight:normal; letter-spacing:2px; margin:0 0 6px; }
  p.hint { color:#999; font-size:14px; margin:0 0 22px; text-align:center; line-height:1.5; }
  form { width:100%; max-width:420px; display:flex; gap:10px; }
  input { flex:1; font:inherit; font-size:22px; padding:14px; border:1px solid #e8f55a;
          background:#000; color:#e8f55a; border-radius:8px; outline:none; }
  button { font:inherit; font-size:18px; padding:0 18px; border:none; border-radius:8px;
           background:#e8f55a; color:#111; }
  button:disabled { opacity:.4; }
  #status { color:#999; margin:18px 0 10px; font-size:14px; min-height:20px; }
  pre { width:100%; max-width:420px; white-space:pre-wrap; font-size:18px; line-height:1.6;
        margin:0; min-height:120px; }
  .done { color:#e8f55a; } .todo { color:#333; } .now { color:#111; background:#e8f55a; }
  .word { text-decoration: underline; }
  #tr { width:100%; max-width:420px; color:#bbb; font-family: Georgia, serif; font-style:italic;
        font-size:17px; margin-top:18px; line-height:1.5; }
</style></head><body>
<h1>POETIC MACHINE</h1>
<p class="hint">Say one word to the machine.<br>Tap the box, then the 🎤 on your keyboard.</p>
<form id="f">
  <input id="w" autocomplete="off" autocapitalize="none" placeholder="one word…">
  <button id="b">write</button>
</form>
<div id="status"></div>
<pre id="poem"></pre>
<div id="tr"></div>
<script>
const f = document.getElementById('f'), w = document.getElementById('w'),
      b = document.getElementById('b'), st = document.getElementById('status'),
      poem = document.getElementById('poem'), tr = document.getElementById('tr');
f.onsubmit = async (e) => {
  e.preventDefault();
  const word = (w.value.match(/[A-Za-z']+/) || [''])[0];
  if (!word) { st.textContent = 'one English word, please'; return; }
  b.disabled = true;
  const r = await fetch('/poem', {method:'POST', headers:{'Content-Type':'application/json'},
                                  body: JSON.stringify({word})});
  const j = await r.json();
  st.textContent = j.message;
  w.value = '';
  b.disabled = false;
};
function esc(s){return s.replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]));}
async function poll() {
  try {
    const s = await (await fetch('/status')).json();
    if (s.code) {
      // 按已经翻到第几块，给诗上色
      let html = '', k = 0, idx = s.index;
      const chunks = s.chunks;
      let pos = 0, code = s.code;
      // 把每一块在原文里找出来，依次着色（观众的词加下划线）
      const parts = [];
      for (const [c, isWord] of chunks) {
        const at = code.indexOf(c, pos);
        if (at < 0) { k++; continue; }
        parts.push([at, at + c.length, k++, isWord]);
        pos = at + c.length;
      }
      let last = 0;
      for (const [a, e, i, isWord] of parts) {
        html += '<span class="' + (idx >= chunks.length ? 'done' : 'todo') + '">' + esc(code.slice(last, a)) + '</span>';
        const cls = (i < idx ? 'done' : (i === idx ? 'now' : 'todo')) + (isWord ? ' word' : '');
        html += '<span class="' + cls + '">' + esc(code.slice(a, e)) + '</span>';
        last = e;
      }
      html += '<span class="' + (idx >= chunks.length ? 'done' : 'todo') + '">' + esc(code.slice(last)) + '</span>';
      poem.innerHTML = html;
      tr.textContent = (idx >= chunks.length) ? s.translation : '';
    }
    if (!s.busy && s.queue === 0) st.textContent = s.code ? 'say another word' : '';
    else if (s.queue > 0) st.textContent = 'waiting in line: ' + s.queue;
    else st.textContent = 'writing…';
  } catch (e) {}
  setTimeout(poll, 700);
}
poll();
</script>
</body></html>"""


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass  # 不在终端刷屏

    def send_json(self, obj, code=200):
        body = json.dumps(obj).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/status":
            with lock:
                data = {k: state[k] for k in ("busy", "word", "code", "translation",
                                              "chunks", "index")}
                data["queue"] = len(state["queue"])
            self.send_json(data)
            return
        body = PAGE.encode()
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_POST(self):
        if self.path != "/poem":
            self.send_json({"message": "not found"}, 404)
            return
        try:
            n = int(self.headers.get("Content-Length", 0))
            word = json.loads(self.rfile.read(n) or b"{}").get("word", "")
        except (ValueError, json.JSONDecodeError):
            word = ""
        m = re.findall(r"[A-Za-z']+", word)
        if not m:
            self.send_json({"message": "one English word, please"})
            return
        word = m[0].lower()[:12]
        with lock:
            if len(state["queue"]) >= 3:
                self.send_json({"message": "the machine is busy, try again soon"})
                return
            state["queue"].append(word)
            ahead = len(state["queue"]) - 1 + (1 if state["busy"] else 0)
        print(f"📱 收到：{word}")
        self.send_json({"message": f"“{word}” received" + (f", {ahead} ahead" if ahead else "")})


def local_ip():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        s.connect(("8.8.8.8", 80))
        return s.getsockname()[0]
    except OSError:
        return "127.0.0.1"
    finally:
        s.close()


def main():
    test_mode = "--test" in sys.argv
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    panel = FakePanel() if test_mode else Panel(args[0] if args else None)
    threading.Thread(target=performer, args=(panel,), daemon=True).start()

    server = ThreadingHTTPServer(("", PORT), Handler)
    print(f"\n手机浏览器打开：  http://{local_ip()}:{PORT}")
    print("（手机和电脑要在同一个热点里；Ctrl+C 退出）\n")
    server.serve_forever()


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\n已退出")
