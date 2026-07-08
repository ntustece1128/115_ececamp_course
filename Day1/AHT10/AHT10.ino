#include <Wire.h>

#define AHT10_ADDR 0x38

void setup(){
    // 初始化
    Serial.begin(115200);

    // AHT10 
    Wire.begin();
    Wire.beginTransmission(AHT10_ADDR);
    Wire.write(0xE1);
    Wire.write(0x08);
    Wire.write(0x00);
    Wire.endTransmission();
    delay(50);
    Serial.println("AHT10 Ready");
}

void loop(){ 
    // 啟動量測
    Wire.beginTransmission(AHT10_ADDR);
    Wire.write(0xAC);
    Wire.write(0x33);
    Wire.write(0x00);
    Wire.endTransmission();
    delay(800);

    // 讀取 6 Bytes
    Wire.requestFrom(AHT10_ADDR, 6);
    if (Wire.available() == 6){
        uint8_t data[6];
        for (int i = 0;
             i < 6;
             i++)
            data[i] = Wire.read();
        // bit7 = Busy
        if (data[0] & 0x80)
        {
            Serial.println("Sensor Busy");
            return;
        } 
        // 20-bit Humidity
        uint32_t rawHumidity = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | ((data[3] & 0xF0) >> 4);
        
        // 20-bit Temperature
        uint32_t rawTemperature = ((uint32_t)(data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];
        float humidity = rawHumidity * 100.0 / 1048576.0;
        float temperature = rawTemperature * 200.0 / 1048576.0 - 50.0;
        Serial.print("Temperature: ");
        Serial.print(temperature, 2);
        Serial.print(" °C");
        Serial.print(" Humidity: ");
        Serial.print(humidity, 2);
        Serial.println(" %RH");
    }
    else{
        Serial.println("Read Error");
    }
    delay(1000);
}