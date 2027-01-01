# 互動設計實作 · Arduino Nano

| 作業 | 程式 | 操作方式 |
| --- | --- | --- |
| HW1 | [山色流光](HW1/HW1_ShadowLamp/HW1_ShadowLamp.ino) | 按一下按鈕，讓山形剪影燈依序切換六種顏色。 |
| HW2 | [需要關愛的麋鹿](HW2/HW2_MoodToy/HW2_MoodToy.ino) | 每次按下按鈕增加一點心情分數，停止互動五秒後逐漸扣分。燈色隨分數在紅、綠、藍之間漸變。 |
| HW3-1 | [應援棒](HW3-1/HW3_1_LightStick/HW3_1_LightStick.ino) | 短按放開換色，長按 0.8 秒切換恆亮、閃爍、呼吸與雙心跳模式。 |
| HW3-2 | [第四題 · 按鈕控制](HW3-2/HW3_2A_Button/HW3_2A_Button.ino) | 按住時黃燈亮起，放開後熄滅。 |
| HW3-2 | [第五題 · 模式切換](HW3-2/HW3_2B_BlinkModes/HW3_2B_BlinkModes.ino) | 每按一下依序切換恆亮、慢閃、中閃、快閃，再回到恆亮。 |

## 接線與執行

用 Arduino IDE 開啟各資料夾內同名的 `.ino`，選擇 Arduino Nano 與對應的序列埠，每次上傳一支程式。

| 模組 | Nano 接腳 |
| --- | --- |
| 按鈕模組 | IN 接 D2，VCC 接 5V，GND 接 GND |
| 共陽 RGB 模組（HW1、HW2、HW3-1） | V 接 3V3，R 接 D10，G 接 D11，B 接 D9 |
| 黃色 LED（HW3-2） | D3 串聯 220 Ω 電阻後接長腳，短腳接 GND |

按鈕的有效電位由各程式的 `PRESSED` 設定。若要換用其他按鈕模組，先確認按下時的數位讀值，再選用 `HIGH` 或 `LOW`。
