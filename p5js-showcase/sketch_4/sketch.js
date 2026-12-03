// 符号字模数据库
const FONT_5x5 = {
  ' ': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0]],
  ':': [[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0]],
  '-': [[0,0,0,0,0],[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0],[0,0,0,0,0]],
  '>': [[1,0,0,0,0],[0,1,0,0,0],[0,0,1,0,0],[0,1,0,0,0],[1,0,0,0,0]],
  '<': [[0,0,0,0,1],[0,0,0,1,0],[0,0,1,0,0],[0,0,0,1,0],[0,0,0,0,1]],
  '_': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[1,1,1,1,1]],
  '.': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,1,1,0,0]],
  '=': [[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0]],
  '+': [[0,0,0,0,0],[0,0,1,0,0],[0,1,1,1,0],[0,0,1,0,0],[0,0,0,0,0]],
  '|': [[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0]],
  '/': [[0,0,0,0,1],[0,0,0,1,0],[0,0,1,0,0],[0,1,0,0,0],[1,0,0,0,0]],
  '\\':[[1,0,0,0,0],[0,1,0,0,0],[0,0,1,0,0],[0,0,0,1,0],[0,0,0,0,1]],
};

let cognitiveState = "OBSERVING"; 
let currentThoughtLines = [
  "   ",
  "-> :",
  "    ..."
];

let targetThoughtLines = [...currentThoughtLines];
let statusText = "[ PYTHON LOGIC ENGINE ACTIVE ]";

let cam;
let prevPixels = []; 
let camReady = false;

// 原生音频变量
let audioCtx, analyser, micStream;
let audioEnergy = 0;
let audioStarted = false;

let accumulatedEnergy = 0;
let lastCogntiveCycle = 0;

// 网格布局参数（将宽度适当调小，使其在编辑器预览中更易居中显示）
const cols = 45;
const rows = 30;
let cellW, cellH;

function setup() {
  createCanvas(900, 600); // 调整为更紧凑的画布尺寸
  cellW = width / cols;
  cellH = height / rows;

  cam = createCapture(VIDEO, () => {
    camReady = true;
  });
  cam.size(cols, rows); 
  cam.hide();
}

function draw() {
  background(230, 225, 205); // 复古米黄底色

  // 1. 获取音频能量
  if (audioStarted && analyser) {
    let data = new Uint8Array(analyser.frequencyBinCount);
    analyser.getByteFrequencyData(data);
    let sum = 0;
    for (let i = 0; i < data.length; i++) {
      sum += data[i];
    }
    audioEnergy = sum / data.length; 
  }

  // 2. 获取画面动作幅度
  let motionAmount = 0;
  if (camReady && cam.loadedmetadata) {
    cam.loadPixels();
    if (cam.pixels && cam.pixels.length > 0) {
      if (prevPixels.length === cam.pixels.length) {
        let diffSum = 0;
        for (let i = 0; i < cam.pixels.length; i += 4) {
          let diff = abs(cam.pixels[i] - prevPixels[i]);
          diffSum += diff;
        }
        motionAmount = diffSum / (cam.pixels.length / 4);
      }
      prevPixels = Array.from(cam.pixels);
    }
  }

  // 3. 认知演进逻辑
  accumulatedEnergy += (audioEnergy + motionAmount * 0.1);

  let now = millis();
  if (now - lastCogntiveCycle > 5000 || (accumulatedEnergy > 2500 && cognitiveState === "OBSERVING")) {
    
    if (cognitiveState === "OBSERVING") {
      cognitiveState = "ANALYZING";
      statusText = "[ EXEC: def analyze(): ]";
      targetThoughtLines = [
        "if -- > :",
        "    ...",
        "    == / \\"
      ];
      lastCogntiveCycle = now;
      
    } else if (cognitiveState === "ANALYZING") {
      cognitiveState = "SYNTHESIZING";
      statusText = "[ EXEC: return result ]";
      
      if (accumulatedEnergy > 3500) {
        targetThoughtLines = [
          "while True:",
          "    / \\ +",
          "    -> ===="
        ];
      } else {
        targetThoughtLines = [
          "for _ in :",
          "    ...",
          "    <----->"
        ];
      }
      accumulatedEnergy = 0; 
      lastCogntiveCycle = now;
      
    } else {
      cognitiveState = "OBSERVING";
      statusText = "[ EXEC: pass ]";
      targetThoughtLines = [
        "   ",
        "-> :",
        "    ..."
      ];
      lastCogntiveCycle = now;
    }
  }

  // 平滑过渡符号流
  for (let i = 0; i < currentThoughtLines.length; i++) {
    if (frameCount % 15 === 0 && currentThoughtLines[i] !== targetThoughtLines[i]) {
      currentThoughtLines[i] = targetThoughtLines[i];
    }
  }

  // 4. 统一网格渲染（背景人像与居中文字）
  push();
  noStroke();

  for (let y = 0; y < rows; y++) {
    for (let x = 0; x < cols; x++) {
      let cx = x * cellW + cellW / 2;
      let cy = y * cellH + cellH / 2;
      let dotSize = cellW * 0.65; 

      let isTextDot = checkTextGrid(x, y);

      let isHumanDark = false;
      if (camReady && cam.pixels && cam.pixels.length > 0) {
        let camIndex = (x + y * cols) * 4;
        let r = cam.pixels[camIndex];
        let g = cam.pixels[camIndex + 1];
        let b = cam.pixels[camIndex + 2];
        let bright = (r + g + b) / 3;
        if (bright < 110) {
          isHumanDark = true;
        }
      }

      // 渲染优先级：居中符号流 > 人像灰点 > 底色网格
      if (isTextDot) {
        fill(30, 35, 40, 255); 
        circle(cx, cy, dotSize * 1.1);
      } else if (isHumanDark) {
        fill(120, 125, 130, 180); 
        circle(cx, cy, dotSize * 0.8);
      } else {
        fill(205, 200, 185, 100); 
        circle(cx, cy, dotSize * 0.4);
      }
    }
  }
  pop();

  // 5. 底部状态栏
  drawDashboard(audioEnergy, motionAmount);
}

// 核心优化：动态计算每一行的宽度，实现绝对居中对齐
function checkTextGrid(x, y) {
  let totalRowsHeight = currentThoughtLines.length * 6; // 估算文本总高度
  let startRow = Math.floor((rows - totalRowsHeight) / 2); // 垂直居中起始行

  for (let lineIdx = 0; lineIdx < currentThoughtLines.length; lineIdx++) {
    let lineStr = currentThoughtLines[lineIdx];
    let lineRowStart = startRow + lineIdx * 6; 
    
    // 计算当前行文本的总列宽（每个字符5列 + 1列间距）
    let lineWidthCols = lineStr.length * 6 - 1;
    let charColStart = Math.floor((cols - lineWidthCols) / 2); // 水平居中起始列
    
    if (y >= lineRowStart && y < lineRowStart + 5) {
      for (let c = 0; c < lineStr.length; c++) {
        let ch = lineStr[c];
        let currentглеCol = charColStart + c * 6;
        
        if (ch !== ' ') {
          let matrix = FONT_5x5[ch] || FONT_5x5['-'];
          if (x >= currentглеCol && x < currentглеCol + 5) {
            let mRow = y - lineRowStart;
            let mCol = x - currentглеCol;
            if (matrix[mRow] && matrix[mRow][mCol] === 1) {
              return true;
            }
          }
        }
      }
    }
  }
  return false;
}

// 绘制底部状态栏
function drawDashboard(audioEnergy, motionAmount) {
  push();
  fill(50, 55, 60, 220);
  rect(0, height - 35, width, 35);
  
  fill(240, 240, 230);
  textSize(13);
  textFont("Courier New");
  noStroke();
  text(`[ ${statusText} ]  [ AUDIO: ${Math.floor(audioEnergy)} ]  [ CLICK TO RUN ]`, 15, height - 12);
  pop();
}

// 点击屏幕启动音频
function mousePressed() {
  if (!audioStarted) {
    try {
      audioCtx = new (window.AudioContext || window.webkitAudioContext)();
      navigator.mediaDevices.getUserMedia({ audio: true, video: false })
        .then(stream => {
          micStream = stream;
          let source = audioCtx.createMediaStreamSource(stream);
          analyser = audioCtx.createAnalyser();
          analyser.fftSize = 256;
          source.connect(analyser);
          audioStarted = true;
          statusText = "EXEC: active_loop()";
        })
        .catch(err => {
          statusText = "EXEC: error_permission";
        });
    } catch (e) {
      console.log(e);
    }
  }
}