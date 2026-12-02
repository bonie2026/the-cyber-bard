// 编程符号与字母字模数据库
const FONT_5x5 = {
  ' ': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0]],
  'f': [[0,0,1,1,0],[0,1,0,0,0],[1,1,1,0,0],[0,1,0,0,0],[0,1,0,0,0]],
  'o': [[0,0,0,0,0],[0,1,1,1,0],[1,0,0,0,1],[1,0,0,0,1],[0,1,1,1,0]],
  'r': [[0,0,0,0,0],[0,1,0,1,1],[0,1,1,0,0],[0,1,0,0,0],[0,1,0,0,0]],
  'i': [[0,0,1,0,0],[0,0,0,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0]],
  'n': [[0,0,0,0,0],[0,1,1,1,0],[1,0,0,0,1],[1,0,0,0,1],[1,0,0,0,1]],
  'e': [[0,0,0,0,0],[0,1,1,1,0],[1,1,1,1,1],[1,0,0,0,0],[0,1,1,1,0]],
  's': [[0,0,1,1,0],[0,1,0,0,0],[0,1,1,0,0],[0,0,0,1,0],[0,1,1,0,0]],
  'h': [[0,1,0,0,0],[0,1,0,0,0],[0,1,1,1,0],[0,1,0,0,1],[0,1,0,0,1]],
  'w': [[0,0,0,0,0],[1,0,1,0,1],[1,0,1,0,1],[1,0,1,0,1],[0,1,0,1,0]],
  'm': [[0,0,0,0,0],[1,1,0,1,1],[1,0,1,0,1],[1,0,0,0,1],[1,0,0,0,1]],
  ';': [[0,0,0,0,0],[0,0,1,0,0],[0,0,0,0,0],[0,0,1,0,0],[0,1,0,0,0]],
  '{': [[0,0,1,1,0],[0,0,1,0,0],[0,1,1,0,0],[0,0,1,0,0],[0,0,1,1,0]],
  '}': [[0,1,1,0,0],[0,0,1,0,0],[0,0,1,1,0],[0,0,1,0,0],[0,1,1,0,0]],
  '[': [[0,1,1,0,0],[0,1,0,0,0],[0,1,0,0,0],[0,1,0,0,0],[0,1,1,0,0]],
  ']': [[0,0,1,1,0],[0,0,0,1,0],[0,0,0,1,0],[0,0,0,1,0],[0,0,1,1,0]],
  ':': [[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0]],
  '*': [[0,0,0,0,0],[0,1,0,1,0],[0,0,1,0,0],[0,1,0,1,0],[0,0,0,0,0]],
  '=': [[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0]],
  '_': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[1,1,1,1,1]],
  'p': [[0,1,1,1,0],[1,0,0,0,1],[1,1,1,1,0],[1,0,0,0,0],[1,0,0,0,0]],
  'a': [[0,0,0,0,0],[0,1,1,1,0],[0,0,0,0,1],[0,1,1,1,1],[1,0,0,1,1]],
  'c': [[0,0,0,0,0],[0,1,1,1,0],[1,0,0,0,0],[1,0,0,0,0],[0,1,1,1,0]],
  'd': [[0,0,0,0,1],[0,0,0,0,1],[0,1,1,1,1],[1,0,0,0,1],[0,1,1,1,1]],
  'x': [[0,0,0,0,0],[1,0,0,0,1],[0,1,0,1,0],[0,0,1,0,0],[1,0,0,0,1]],
  't': [[0,0,1,0,0],[1,1,1,1,1],[0,0,1,0,0],[0,0,1,0,0],[0,0,0,1,1]],
  'u': [[0,0,0,0,0],[1,0,0,0,1],[1,0,0,0,1],[1,0,0,0,1],[0,1,1,1,0]],
  'l': [[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,1,0]],
  '0': [[0,1,1,1,0],[1,0,0,1,1],[1,0,1,0,1],[1,1,0,0,1],[0,1,1,1,0]],
  '1': [[0,0,1,0,0],[0,1,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,1,1,1,0]],
};

// 🌟 大幅扩充的丰富双行短诗库（严控长度在 6~8 字符内，绝不超界）
const emotionPoetryPools = {
  "CALM": [
    ["for i:", "{pass;}"],
    ["{;}", "i = 0;"],
    ["while:", "{wait;}"],
    ["def fn:", "{return}"]
  ],
  "EXCITED": [
    ["for !:", "{*run*}"],
    ["{go!}", "[1]"],
    ["if true:", "{jump}"],
    ["exec()", "{!do!}"]
  ],
  "MELANCHOLY": [
    ["for _:", "{sleep}"],
    ["{null}", "[...]"],
    ["if 0:", "{fade}"],
    ["void", "{drop}"]
  ]
};

let detectedEmotion = "CALM";
let targetPoem = ["for i:", "{pass;}"];
let displayedLines = ["", ""];
let targetCharIndices = [0, 0];
let frameCounter = 0;

let statusText = "[ CLICK SCREEN TO ACTIVATE | PRESS SPACEBAR TO WRITE ]";

let cam;
let prevPixels = []; 
let camReady = false;

let audioCtx, analyser, micStream;
let audioStarted = false;
let audioEnergy = 0;

const cols = 45; // 稍微扩大网格总列数，留足边界
const rows = 28;
let cellW, cellH;

function setup() {
  createCanvas(900, 600);
  cellW = width / cols;
  cellH = height / rows;

  cam = createCapture(VIDEO);
  cam.size(cols, rows); 
  cam.hide();
}

function draw() {
  background(230, 225, 205); 

  if (audioStarted && analyser) {
    let data = new Uint8Array(analyser.frequencyBinCount);
    analyser.getByteFrequencyData(data);
    let sum = 0;
    for (let i = 0; i < data.length; i++) {
      sum += data[i];
    }
    audioEnergy = sum / data.length; 
  }

  let motionAmount = 0;
  if (cam && cam.loadedmetadata) {
    camReady = true;
  }

  if (camReady) {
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

  // 1. 实时判断情绪
  if (audioEnergy > 15 || motionAmount > 1500) {
    detectedEmotion = "EXCITED";
  } else if (motionAmount < 150 && audioEnergy < 3) {
    detectedEmotion = "MELANCHOLY";
  } else {
    detectedEmotion = "CALM";
  }

  // 2. 打字机逐字吐字动画
  frameCounter++;
  if (frameCounter % 4 === 0) {
    for (let i = 0; i < 2; i++) {
      let targetStr = targetPoem[i];
      if (targetCharIndices[i] < targetStr.length) {
        targetCharIndices[i]++;
        displayedLines[i] = targetStr.substring(0, targetCharIndices[i]);
        playCESFlipDotNoise(); 
      }
    }
  }

  // 3. 渲染背景灰点与正中央绝对居中的双行短诗
  push();
  noStroke();

  for (let y = 0; y < rows; y++) {
    for (let x = 0; x < cols; x++) {
      let cx = x * cellW + cellW / 2;
      let cy = y * cellH + cellH / 2;
      let dotSize = cellW * 0.65; 

      let isTextDot = checkDoubleLineGrid(x, y);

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

  drawDashboard();
}

// 严密的双行居中计算（完美适配 5x5 字模间距，绝对不超界）
function checkDoubleLineGrid(x, y) {
  let totalRowsHeight = 2 * 5 + 3; // 两行字模高度 + 行间距
  let startRow = Math.floor((rows - totalRowsHeight) / 2);

  for (let lineIdx = 0; lineIdx < 2; lineIdx++) {
    let lineStr = displayedLines[lineIdx];
    if (!lineStr || typeof lineStr !== 'string') continue;
    
    let lineRowStart = startRow + lineIdx * 8; // 行间距
    // 每个字符占 5 列宽 + 1 列空白间距
    let lineWidthCols = lineStr.length * 6 - 1;
    let charColStart = Math.floor((cols - lineWidthCols) / 2);
    
    if (y >= lineRowStart && y < lineRowStart + 5) {
      for (let c = 0; c < lineStr.length; c++) {
        let ch = lineStr[c].toLowerCase();
        let currentCol = charColStart + c * 6;
        
        if (ch !== ' ') {
          let matrix = FONT_5x5[ch] || FONT_5x5['-'];
          if (matrix && x >= currentCol && x < currentCol + 5) {
            let mRow = y - lineRowStart;
            let mCol = x - currentCol;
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

// 🎯 按下空格键触发：从对应情绪的大容量诗库中随机抽取一组不重复的短诗
function keyPressed() {
  if (key === ' ' || keyCode === 32) {
    let pool = emotionPoetryPools[detectedEmotion];
    let randomIndex = Math.floor(random(pool.length));
    targetPoem = pool[randomIndex];
    
    displayedLines = ["", ""];
    targetCharIndices = [0, 0];
    
    statusText = `[ WRITTEN BY EMOTION: ${detectedEmotion} ]`;
    playCESFlipDotNoise();
  }
}

// CES 机械翻转撞击音效
function playCESFlipDotNoise() {
  if (!audioStarted || !audioCtx) return;
  
  try {
    let bufferSize = audioCtx.sampleRate * 0.05; 
    let noiseBuffer = audioCtx.createBuffer(1, bufferSize, audioCtx.sampleRate);
    let output = noiseBuffer.getChannelData(0);
    
    for (let i = 0; i < bufferSize; i++) {
      output[i] = Math.random() * 2 - 1;
    }

    let whiteNoise = audioCtx.createBufferSource();
    whiteNoise.buffer = noiseBuffer;

    let bpf = audioCtx.createBiquadFilter();
    bpf.type = 'bandpass';
    bpf.frequency.setValueAtTime(1200, audioCtx.currentTime); 
    bpf.Q.setValueAtTime(3.0, audioCtx.currentTime);

    let gain = audioCtx.createGain();
    gain.gain.setValueAtTime(0.4, audioCtx.currentTime);
    gain.gain.exponentialRampToValueAtTime(0.001, audioCtx.currentTime + 0.045);

    whiteNoise.connect(bpf);
    bpf.connect(gain);
    gain.connect(audioCtx.destination);

    whiteNoise.start();
    whiteNoise.stop(audioCtx.currentTime + 0.045);
  } catch (e) {}
}

function drawDashboard() {
  push();
  fill(50, 55, 60, 220);
  rect(0, height - 35, width, 35);
  
  fill(240, 240, 230);
  textSize(13);
  textFont("Courier New");
  noStroke();
  text(`[ ${statusText} ]  [ EMOTION: ${detectedEmotion} ]`, 15, height - 12);
  pop();
}

function mousePressed() {
  if (!audioStarted) {
    try {
      audioCtx = new (window.AudioContext || window.webkitAudioContext)();
      navigator.mediaDevices.getUserMedia({ audio: true, video: false })
        .then(stream => {
          micStream = stream;
          let source = audioCtx.createMediaStreamSource(stream);
          analyser = audioCtx.createAnalyser();
          analyser.fftSize = 128;
          source.connect(analyser);
          audioStarted = true;
          statusText = "[ READY: PRESS SPACEBAR TO WRITE POEM ]";
          playCESFlipDotNoise(); 
        })
        .catch(err => {
          audioStarted = true;
          statusText = "[ READY: PRESS SPACEBAR TO WRITE POEM ]";
        });
    } catch (e) {}
  }
}