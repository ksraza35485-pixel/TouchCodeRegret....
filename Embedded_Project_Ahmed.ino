//==============================================================
// 📖 Object-Oriented Programming Lab Project
// 👨‍💻 Author     : Ahmed Raza
// 🗿 Alias      : Prof. Sergio
// 🎓 Instructor : ENGR [RANA TALHA KHALID]
// ⚙️ Motto      : "Talk less. Compile more."
//==============================================================
#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int pinRelay = 5;
const int pinBuzzer = 4;
const int btnSet = A0, btnUp = A1, btnDown = A2, btnStart = A3;

int h = 0, m = 0, s = 0;
int menuMode = 0;
bool relayActive = false;
DateTime startDateTime;
long targetDurationSeconds = 0;

void setup()
 {
  pinMode(pinRelay, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  digitalWrite(pinRelay, HIGH);
  
  pinMode(btnSet, INPUT_PULLUP);
  pinMode(btnUp, INPUT_PULLUP);
  pinMode(btnDown, INPUT_PULLUP);
  pinMode(btnStart, INPUT_PULLUP);

  lcd.begin();
  lcd.backlight();
  rtc.begin();
  lcd.print("RTC Timer Ready");
  delay(1000);
}

void loop() 
{
  if (!relayActive)
   {
    handleMenu();
    updateLCD();
    if (digitalRead(btnStart) == LOW)
     {
      startTimer();
      delay(500);
    }
  } else
   {
    runTimer();
  }
}

void handleMenu() 
{
  if (digitalRead(btnSet) == LOW) 
  { 
    menuMode = (menuMode + 1) % 4; delay(200); 
  }
  int *val = (menuMode == 1) ? &h : (menuMode == 2) ? &m : (menuMode == 3) ? &s : NULL;
  if (val != NULL)
   {
    if (digitalRead(btnUp) == LOW)
     { (*val)++; delay(150);
      }
    if (digitalRead(btnDown) == LOW && *val > 0) { (*val)--; delay(150); 
   }
  }
}

void updateLCD()
 {
  lcd.setCursor(0, 0);
  lcd.print(menuMode == 0 ? "Set Time:       " : "Editing:        ");
  lcd.setCursor(0, 1);
  lcd.print(h < 10 ? "0" : ""); lcd.print(h); lcd.print(":");
  lcd.print(m < 10 ? "0" : ""); lcd.print(m); lcd.print(":");
  lcd.print(s < 10 ? "0" : ""); lcd.print(s);
  lcd.print(menuMode > 0 ? " <" : "  ");
}

void startTimer() 
{
  startDateTime = rtc.now();
  targetDurationSeconds = (h * 3600L) + (m * 60L) + s;
  if (targetDurationSeconds > 0)
   {
    relayActive = true;
    digitalWrite(pinRelay, LOW);
  }
}

void runTimer() 
{
  long elapsed = rtc.now().unixtime() - startDateTime.unixtime();
  long remaining = targetDurationSeconds - elapsed;

  if (remaining <= 0)
   {
    relayActive = false;
    digitalWrite(pinRelay, HIGH);
    for(int i=0; i<2; i++)
    {
      digitalWrite(pinBuzzer, HIGH); delay(500);
      digitalWrite(pinBuzzer, LOW); delay(500);
    }
    lcd.clear(); lcd.print("Time Finished!"); delay(2000);
  } else
   {
    lcd.setCursor(0, 0); lcd.print("Running:        ");
    lcd.setCursor(0, 1);
    lcd.print(remaining / 3600); lcd.print(":");
    lcd.print((remaining % 3600) / 60); lcd.print(":");
    lcd.print(remaining % 60); lcd.print("   ");
  }
}