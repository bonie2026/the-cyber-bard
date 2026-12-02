// 点阵字模数据库 (5x5 矩阵)
const FONT_5x5 = {
  ' ': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0]],
  '0': [[0,1,1,1,0],[1,0,0,0,1],[1,0,0,0,1],[1,0,0,0,1],[0,1,1,1,0]],
  '1': [[0,0,1,0,0],[0,1,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[0,1,1,1,0]],
  'A': [[0,1,1,1,0],[1,0,0,0,1],[1,1,1,1,1],[1,0,0,0,1],[1,0,0,0,1]],
  'E': [[1,1,1,1,1],[1,0,0,0,0],[1,1,1,0,0],[1,0,0,0,0],[1,1,1,1,1]],
  'I': [[1,1,1,1,1],[0,0,1,0,0],[0,0,1,0,0],[0,0,1,0,0],[1,1,1,1,1]],
  'O': [[0,1,1,1,0],[1,0,0,0,1],[1,0,0,0,1],[1,0,0,0,1],[0,1,1,1,0]],
  'S': [[0,1,1,1,1],[1,0,0,0,0],[0,1,1,1,0],[0,0,0,0,1],[1,1,1,1,0]],
  'X': [[1,0,0,0,1],[0,1,0,1,0],[0,0,1,0,0],[0,1,0,1,0],[1,0,0,0,1]],
  '-': [[0,0,0,0,0],[0,0,0,0,0],[1,1,1,1,1],[0,0,0,0,0],[0,0,0,0,0]],
  '>': [[1,0,0,0,0],[0,1,0,0,0],[0,0,1,0,0],[0,1,0,0,0],[1,0,0,0,0]],
  '_': [[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[0,0,0,0,0],[1,1,1,1,1]],
  ':': [[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0],[0,1,0,0,0],[0,0,0,0,0]],
};

let currentPoem = [];
let detectedEmotion = "CALM"; 
let statusText = "[ CLICK ANYWHERE TO START AUDIO ]";
let mic, cam;
let prevPixels = []; 
let lastStateChange = 0;
let camReady = false;
let audioStarted = false;

// 网格布局参数（统一对齐）
const cols = 55;
const rows = 35;
let cellW, cellH;

function setup() {
  createCanvas(1100, 700);
  cellW = width / cols;
  cellH = height / rows;

  // 初始化摄像头
  cam = createCapture(VIDEO, () => {
    camReady = true;
  });
  cam.size(cols, rows); // 直接让摄像头分辨率贴合网格，实现完美像素级对应！
  cam.hide();

  updatePoemByEmotion();
}

function draw() {
  background(230, 225, 205); // 经典复古米黄底色

  let motionAmount = 0;
  
  if (camReady && cam.loadedmetadata) {
    cam.loadPixels();
    if (cam.pixels && cam.pixels.length > 0) {
      
      // 计算动作幅度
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

  // 获取声音数据
  let audioEnergy = 0;
  if (audioStarted && mic) {
    let vol = mic.getLevel();
    audioEnergy = vol * 1000;
  }

  // 情绪判定逻辑
  let oldEmotion = detectedEmotion;
  if (audioEnergy > 20 || motionAmount > 1500) {
    detectedEmotion = "EXCITED";
  } else if (motionAmount < 200 && millis() - lastStateChange > 5000) {
    detectedEmotion = "SAD";
  } else if (detectedEmotion !== "EXCITED" && detectedEmotion !== "SAD") {
    detectedEmotion = "CALM";
  }

  if (oldEmotion !== detectedEmotion) {
    updatePoemByEmotion();
    lastStateChange = millis();
  }

  // ==========================================
  // 统一网格渲染：背景人像与文字在同一网格对齐
  // ==========================================
  push();
  noStroke();

  for (let y = 0; y < rows; y++) {
    for (let x = 0; x < cols; x++) {
      let cx = x * cellW + cellW / 2;
      let cy = y * cellH + cellH / 2;
      let dotSize = cellW * 0.65; // 圆点大小

      // 1. 检查当前网格点是否属于上层文字
      let isTextDot = checkTextGrid(x, y);

      // 2. 检查当前网格点是否属于底层人像暗色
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

      // 3. 渲染逻辑：文字优先，其次是人像背景，最后是空白点
      if (isTextDot) {
        fill(30, 35, 40, 255); // 文字点（深黑，高亮）
        circle(cx, cy, dotSize * 1.1);
      } else if (isHumanDark) {
        fill(120, 125, 130, 180); // 人像背景点（柔和的灰色圆点）
        circle(cx, cy, dotSize * 0.8);
      } else {
        fill(205, 200, 185, 100); // 极淡的底网格点（保持机械点阵盘的质感）
        circle(cx, cy, dotSize * 0.4);
      }
    }
  }
  pop();

  // 绘制状态看板（底部文字说明）
  drawDashboard(audioEnergy, motionAmount);
}

// 检查某个网格坐标 (x, y) 是否有文字通过
function checkTextGrid(x, y) {
  let startRow = 3;
  for (let lineIdx = 0; lineIdx < currentPoem.length; lineIdx++) {
    let lineStr = currentPoem[lineIdx];
    let lineRowStart = startRow + lineIdx * 7; // 每行占用 7 个网格高度
    
    if (y >= lineRowStart && y < lineRowStart + 5) {
      let charColStart = 4; // 从第 4 列开始排布文字
      for (let c = 0; c < lineStr.length; c++) {
        let ch = lineStr[c].toUpperCase();
        let matrix = FONT_5x5[ch] || FONT_5x5['X'];
        
        if (x >= charColStart && x < charColStart + 5) {
          let mRow = y - lineRowStart;
          let mCol = x - charColStart;
          if (matrix[mRow] && matrix[mRow][mCol] === 1) {
            return true;
          }
        }
        charColStart += 6; // 每个字符占 5 列 + 1 列间距
      }
    }
  }
  return false;
}

// 绘制底部状态看板
function drawDashboard(audioEnergy, motionAmount) {
  push();
  fill(50, 55, 60, 220);
  rect(0, height - 40, width, 40);
  
  fill(240, 240, 230);
  textSize(14);
  textFont("Courier New");
  noStroke();
  text(`[ STATE: ${detectedEmotion} ]  [ AUDIO: ${Math.floor(audioEnergy)} ]  [ MOTION: ${Math.floor(motionAmount)} ]  [ CLICK SCREEN TO ENABLE MIC ]`, 30, height - 15);
  pop();
}

// 网页端音频激活
function mousePressed() {
  if (!audioStarted) {
    userStartAudio(); 
    mic = new p5.AudioIn();
    mic.start();
    audioStarted = true;
    statusText = "[ SENSING ENVIRONMENT... ]";
  }
}

// 根据情绪更新文本
function updatePoemByEmotion() {
  if (detectedEmotion === "CALM") {
    currentPoem = [
      "HUMAN STATE: CALM",
      "GRID SYSTEM: SYNCED",
      "DATA: 0X0000 PEACE"
    ];
  } else if (detectedEmotion === "EXCITED") {
    currentPoem = [
      "HUMAN STATE: EXCITED",
      "ENERGY SPIKE DETECTED",
      "DATA: 0XFACE JOY"
    ];
  } else if (detectedEmotion === "SAD") {
    currentPoem = [
      "HUMAN STATE: MELANCHOLY",
      "SILENT REFLECTION",
      "DATA: 0XDEAD SLEEP"
    ];
  }
}