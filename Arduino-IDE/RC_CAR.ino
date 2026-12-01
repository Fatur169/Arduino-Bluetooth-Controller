#include <LiquidCrystal_I2C.h>
#include <Wire.h>

char data;
bool smartMode = false;
bool smartMode2 = false;
unsigned long prevTime = 0;
int dis;
int kcp = 255;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
//pcb custom 

  Serial.begin(9600);

  pinMode(3, OUTPUT);//ENA
  pinMode(5 ,OUTPUT);//ENB

  pinMode(6, OUTPUT); // IN1
  pinMode(7, OUTPUT); // IN2
  pinMode(2, OUTPUT); // IN3
  pinMode(4, OUTPUT); // IN4

  pinMode(A2, OUTPUT);  // LED depan
  pinMode(8,  OUTPUT);  // LED belakang
  pinMode(13, OUTPUT);  // BUZZER

  pinMode(A0, OUTPUT); // TRIG
  pinMode(A1, INPUT);  // ECHO

  pinMode(9, INPUT);  // IR kiri, PB1, kaki fisik 15
  pinMode(10, INPUT); // IR kanan, PB2, kaki fisik 16

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("     LA-BOT");
}

int us() {
  digitalWrite(A0, LOW);
  delayMicroseconds(2);
  digitalWrite(A0, HIGH);
  delayMicroseconds(10);
  digitalWrite(A0, LOW);

  long dur = pulseIn(A1, HIGH, 30000);
  if (dur == 0) return 999;
  return dur * 0.034 / 2;
}

void MajuIR() {
  analogWrite(5,255); //Iki speed line follow
  analogWrite(3, 255); 
  
  digitalWrite(7, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(2, HIGH);
  digitalWrite(4, LOW);
}

void KananIR() {
  analogWrite(5, 255); 
  analogWrite(3, 255); 
  
  digitalWrite(7, LOW);
  digitalWrite(6, HIGH);
  digitalWrite(2, HIGH);
  digitalWrite(4, LOW);
}

void KiriIR() {
  analogWrite(5, 255); 
  analogWrite(3, 255); 
  
  digitalWrite(7, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(2, LOW);
  digitalWrite(4, HIGH);
}


void Maju() {
  analogWrite(5, kcp); 
  analogWrite(3, kcp); 
  
  digitalWrite(7, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(2, HIGH);
  digitalWrite(4, LOW);
}

void mundur() {
  analogWrite(5, kcp); 
  analogWrite(3, kcp); 

  digitalWrite(7, LOW);
  digitalWrite(6, HIGH);
  digitalWrite(2, LOW);
  digitalWrite(4, HIGH);
}

void Kanan() {
  analogWrite(5, kcp); 
  analogWrite(3, kcp); 
  
  digitalWrite(7, LOW);
  digitalWrite(6, HIGH);
  digitalWrite(2, HIGH);
  digitalWrite(4, LOW);
}

void Kiri() {
  analogWrite(5, kcp); 
  analogWrite(3, kcp); 
  
  digitalWrite(7, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(2, LOW);
  digitalWrite(4, HIGH);
}

void Stop() {
  analogWrite(5, kcp); 
  analogWrite(3, kcp); 
  
  digitalWrite(7, LOW);
  digitalWrite(6, LOW);
  digitalWrite(2, LOW);
  digitalWrite(4, LOW);
}


void loop() {
if (Serial.available() > 0) {
    data = Serial.read();
    switch (data) {

        case 'W':
        kcp -= 255;
        kcp = constrain(kcp, 0, 255);
  
        lcd.setCursor(0, 1);
        lcd.print("SPD:");
        lcd.print(kcp);
        lcd.print("        ");
        break;

      case 'E':
        kcp += 255;
        kcp = constrain(kcp, 0, 255);

        lcd.setCursor(0, 1);
        lcd.print("SPD:");
        lcd.print(kcp);
        lcd.print("        ");
        break;

      case 'F':
        lcd.setCursor(0, 1);
        lcd.print("MAJU        ");

        smartMode = false;
        smartMode2 = false;
        Maju();
        break;

      case 'B':
        lcd.setCursor(0, 1);
        lcd.print("MUNDUR      ");

        smartMode = false;
        smartMode2 = false;
        mundur();
        digitalWrite(8, HIGH);
        break;

      case 'R':
        lcd.setCursor(0, 1);
        lcd.print("KANAN       ");

        smartMode = false;
        smartMode2 = false;
        Kanan();
        break;

      case 'L':
        lcd.setCursor(0, 1);
        lcd.print("KIRI        ");

        smartMode = false;
        smartMode2 = false;
        Kiri();
        break;

      case 'S':
        lcd.setCursor(0, 1);
        lcd.print("BERHENTI     ");

        smartMode = false;
        smartMode2 = false;
        Stop();
        digitalWrite(8, LOW);
        break;

      case 'Y':
        lcd.setCursor(0, 1);
        lcd.print("BUZZER      ");

        digitalWrite(13, HIGH);
        digitalWrite(8, HIGH);
        delay(200);

        digitalWrite(13, LOW);
        digitalWrite(8, LOW);
        break;

      case 'X':
        lcd.setCursor(0, 1);
        lcd.print("LAMPU ON    ");

        digitalWrite(8, HIGH);
        digitalWrite(A2, HIGH);
        break;

      case 'x':
        lcd.setCursor(0, 1);
        lcd.print("LAMPU OFF   ");

        digitalWrite(8, LOW);
        digitalWrite(A2, LOW);
        break;

      case 'Q':
        lcd.setCursor(0, 1);
        lcd.print("AUTO MODE   ");

        smartMode = true;
        smartMode2 = false;
        break;

      case 'q':
        lcd.setCursor(0, 1);
        lcd.print("MODE OFF    ");

        smartMode = false;
        smartMode2 = false;
        Stop();
        break;

      case 'N':
        lcd.setCursor(0, 1);
        lcd.print("LINE MODE   ");

        smartMode = false;
        smartMode2 = true;
        break;

      case 'n':
        lcd.setCursor(0, 1);
        lcd.print("MODE OFF    ");

        smartMode = false;
        smartMode2 = false;
        Stop();
        break;
    }
  }



  if (smartMode) {
    unsigned long currentMillis = millis();
    if (currentMillis - prevTime >= 100) {
      prevTime = currentMillis;
      dis = us();
      Serial.print("Jarak: ");
      Serial.println(dis);

      if (dis > 25) {
        Maju();
      }

      else {
        Stop();
        delay(100);

        mundur();
        delay(700);

        Stop();
        delay(100);

        Kanan();
        delay(500);

        Stop();
      }
    }
  }

  if (smartMode2) {
   
  
  int IRkiri  = digitalRead(9);
  int IRkanan = digitalRead(10);

  Serial.print("Kiri: ");
  Serial.print(IRkiri);
  Serial.print(" | Kanan: ");
  Serial.println(IRkanan);
  

  if (IRkiri == HIGH && IRkanan == HIGH) {
    Stop();
  }

  else if (IRkiri == LOW && IRkanan == HIGH) {
    KiriIR();
  }

  else if (IRkiri == HIGH && IRkanan == LOW) {
    KananIR();
  }

  if (IRkiri == LOW && IRkanan == LOW) {
      MajuIR();
  }
 }
}
