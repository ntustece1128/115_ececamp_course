// --- 腳位設定 --- 
// ADXL-335 X軸輸出 
const int xPin = A0;
// ADXL-335 Y軸輸出 
const int yPin = __;
// ADXL-335 Z軸輸出 
const int zPin = A2;
// 蜂鳴器正極 
const int buzzerPin = _;

// --- 基準值設定 --- 
//平放時的中心數值大約是 330，但會依供電有些微落差。
// 請打開「序列埠監控視窗」觀察平放時的 X 與 Y 數值，並修改以下兩個變數。 
const int xCenter = 330;
const int yCenter = 330;

void setup() {
    // 設定蜂鳴器腳位為輸出模式 
    pinMode(buzzerPin, ______);
} 

void loop() {
    // 1. 讀取感測器數值 
    int xVal = analogRead(xPin);
    int yVal = ________________;
    int zVal = analogRead(zPin);

    // 2. 計算 X 軸與 Y 軸的「傾斜偏移量」 (利用 abs 取絕對值)
    // 不論是往前/後 (大於或小於中心值)，算出來的偏移量都會是正數 
    int xTilt = ___(____ - _______);
    int _____ = ___(____ - _______);

    // 3. 找出目前傾斜最嚴重的方向
    // 利用 max() 函式，自動挑選 X 或 Y 偏移量比較大的那一個作為基準 
    int maxTilt = max(______, ______);

    // 4. 警報邏輯判斷
    // 設定容許的平放誤差範圍 (偏移量小於 20 都不叫，避免稍微震動就誤報) 
    if (maxTilt > 20) {
        // 將傾斜偏移量 (約 20 ~ 90) 轉換為「嗶聲間隔時間」 (1000毫秒 ~ 5毫秒)
        // 偏移量越大 (越傾斜) -> 算出的 waitTime 越小 (越急促) 
        int waitTime = map(maxTilt, __, __, _____, _);
        // 限制時間範圍，確保安全避免程式當機或節奏亂跳 
        waitTime = constrain(waitTime, 10, 1000);
        // 發出短促嗶聲
        tone(_________, ____);
        // 發出 1000Hz 聲音 (可依喜好更改頻率)
        ________;
        // 嗶聲持續 80 毫秒 
        noTone(________);
        // 關閉聲音
        // 根據算出來的時間，安靜等待 
        delay(________);
    } else {
        // 處於平放狀態，確保蜂鳴器不發出聲音 noTone(buzzerPin);
        delay(50);
    } 
}