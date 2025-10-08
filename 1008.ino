// --- 腳位設定 ---
int redPin = 9;
int greenPin = 10;
int bluePin = 11;

// --- 顏色陣列 (R, G, B) ---
int colors[][3] = {
  {255, 0, 0},     // 紅
  {255, 127, 0},   // 橙
  {255, 255, 0},   // 黃
  {0, 255, 0},     // 綠
  {0, 0, 255},     // 藍
  {75, 0, 130},    // 靛
  {148, 0, 211}    // 紫
};
const int numColors = sizeof(colors) / sizeof(colors[0]);

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  // -------------------------------
  // 🌈 第一階段：前10秒 彩虹漸變
  // -------------------------------
  int totalTime1 = 10000;  // 10秒
  int stepsPerTransition = 50;
  int delayTime1 = totalTime1 / ((numColors - 1) * stepsPerTransition);

  for (int i = 0; i < numColors - 1; i++) {
    int rStart = colors[i][0];
    int gStart = colors[i][1];
    int bStart = colors[i][2];

    int rEnd = colors[i + 1][0];
    int gEnd = colors[i + 1][1];
    int bEnd = colors[i + 1][2];

    for (int step = 0; step <= stepsPerTransition; step++) {
      int r = rStart + (rEnd - rStart) * step / stepsPerTransition;
      int g = gStart + (gEnd - gStart) * step / stepsPerTransition;
      int b = bStart + (bEnd - bStart) * step / stepsPerTransition;

      // 共陽版本：反相輸出
      analogWrite(redPin, 255 - r);
      analogWrite(greenPin, 255 - g);
      analogWrite(bluePin, 255 - b);
      delay(delayTime1);
    }
  }

  // -------------------------------
  // ⚡ 第二階段：後5秒 快速閃爍兩輪七色
  // -------------------------------
  int totalTime2 = 5000;                     // 後段共 5 秒
  int totalFlashes = numColors * 2;          // 兩輪共 14 次顏色
  int flashDelay = totalTime2 / (totalFlashes * 2);  // 每色亮+滅時間分開計算

  for (int round = 0; round < 2; round++) {  // 跑兩輪
    for (int i = 0; i < numColors; i++) {
      int r = colors[i][0];
      int g = colors[i][1];
      int b = colors[i][2];

      // 亮
      analogWrite(redPin, 255 - r);
      analogWrite(greenPin, 255 - g);
      analogWrite(bluePin, 255 - b);
      delay(flashDelay);

      // 滅
      analogWrite(redPin, 255);
      analogWrite(greenPin, 255);
      analogWrite(bluePin, 255);
      delay(flashDelay);
    }
  }

  // 稍作停頓再重複
  delay(1000);
}
