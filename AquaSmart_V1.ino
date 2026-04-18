#include <Servo.h>
#include <LiquidCrystal_I2C.h>

Servo etetoMotor;  
int phSzenzorPin = A0;   
int ldrPin = A1;         
int tempSzenzorPin = A2; 

int motorPin = 9;        // Mikroszervo (Eteto mechanizmus)
int ledPin = 5;          // Feher LED (Nappali vilagitas imitalasa)
int futoPin = 8;         // Piros LED (futoszal imitalasa)
int hutoPin = 7;         // Kek LED (PC ventillator imitalasa)
int pumpaPin = 6;        // Sarga LED (vizpumpa imitalasa)
int vizszintPin = 2;     // Tolokapcsolo (uszokapcsolo imitalasa)

// --- IDOZITESEK ---
unsigned long utolsoEtetesIdeje = 0;
const unsigned long etetesiIdokoz = 10000UL;

unsigned long utolsoFrissites = 0;
const unsigned long frissitesiIdokoz = 150UL;

// --- ETETO ALLAPOT ---
bool etetesFolyik = false;
unsigned long etetesKezdete = 0;
const unsigned long servoNyitvaIdo = 500UL;

bool futoBekapcsolva = false;
bool hutoBekapcsolva = false;
bool vizHiany = false;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =================================================================
// --- LCD BUFFER ES STRINGEK ---
// =================================================================
String elozoSor1 = "";
String elozoSor2 = "";
String sor1 = ""; 
String sor2 = "";
String levagott = "";  // Seged String az lcdWrite-hoz

// --- LCD FRISSITES CSAK HA VALTOZAS VOLT ---
// A "const String&" biztositja, hogy ne masolodjon le a String a memoriaban feleslegesen
void lcdWrite(int sor, const String& ujSzoveg) {
  String* elozo = (sor == 0) ? &elozoSor1 : &elozoSor2;

  levagott = ujSzoveg.substring(0, 16);

  if (levagott != *elozo) {
    lcd.setCursor(0, sor);
    lcd.print(levagott);

    for (int i = levagott.length(); i < 16; i++) {
      lcd.print(" ");
    }

    *elozo = levagott;
  }
}

void setup() {
  elozoSor1.reserve(20);
  elozoSor2.reserve(20);
  sor1.reserve(20);
  sor2.reserve(20);
  levagott.reserve(20);

  etetoMotor.attach(motorPin);
  etetoMotor.write(0);

  pinMode(ledPin, OUTPUT);
  pinMode(futoPin, OUTPUT);
  pinMode(hutoPin, OUTPUT);
  pinMode(pumpaPin, OUTPUT);
  pinMode(vizszintPin, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("AquaSmart V1.0");
  lcd.setCursor(0, 1);
  lcd.print("LOADING...");
  delay(2000);
}

void loop() {
  unsigned long jelenlegiIdo = millis();

  // =================================================================
  // 1. AUTOMATA ETETO ALLAPOT
  // =================================================================
  if (!etetesFolyik) {
    if (jelenlegiIdo - utolsoEtetesIdeje >= etetesiIdokoz) {
      etetesFolyik = true;
      etetesKezdete = jelenlegiIdo;
      etetoMotor.write(90);

      lcd.setCursor(0, 1);
      lcd.print(">>> ETETES! <<< ");
    }
  } 
  else {
    if (jelenlegiIdo - etetesKezdete >= servoNyitvaIdo) {
      etetoMotor.write(0);
      etetesFolyik = false;
      utolsoEtetesIdeje = jelenlegiIdo;

      lcd.setCursor(0, 1);
      lcd.print("                ");
      elozoSor2 = "";
    }
  }

  // =================================================================
  // 2. FO CIKLUS 
  // =================================================================
  if (jelenlegiIdo - utolsoFrissites >= frissitesiIdokoz) {
    utolsoFrissites = jelenlegiIdo;

    // --- pH SZIMULACIO ---
    int nyersPh = analogRead(phSzenzorPin);
    float phErtek = map(nyersPh, 0, 1023, 40, 100) / 10.0; 

    // --- FENY ---
    int fenyErtek = analogRead(ldrPin);
    int ledFenyero = (fenyErtek < 100) ? 0 : map(fenyErtek, 100, 1023, 255, 0);
    analogWrite(ledPin, ledFenyero);
    int fenySzazalek = map(ledFenyero, 0, 255, 0, 100);

    // --- HOMERSEKLET ---
    int nyersTemp = analogRead(tempSzenzorPin);
    float feszultseg = nyersTemp * (5.0 / 1023.0);
    float homersekletC = (feszultseg - 0.5) * 100.0;

    if (homersekletC <= 15.0) futoBekapcsolva = true;
    else if (homersekletC >= 16.5) futoBekapcsolva = false;

    if (homersekletC >= 20.0) hutoBekapcsolva = true;
    else if (homersekletC <= 18.5) hutoBekapcsolva = false;

    digitalWrite(futoPin, futoBekapcsolva);
    digitalWrite(hutoPin, hutoBekapcsolva);

    // --- VIZSZINT ---
    if (digitalRead(vizszintPin) == HIGH) {
      vizHiany = true;
      digitalWrite(pumpaPin, HIGH);
    } else {
      vizHiany = false;
      digitalWrite(pumpaPin, LOW);
    }

    // =================================================================
    // 3. LCD KIJELZES
    // =================================================================
    if (!etetesFolyik) {

      // --- 1. sor ---
      sor1 = "";
      sor1 += String(homersekletC, 1);
      sor1 += "C pH";
      sor1 += String(phErtek, 1);
      sor1 += vizHiany ? " V:!!" : " V:OK";

      lcdWrite(0, sor1);

      // --- 2. sor ---
      sor2 = "";
      int lapozoSzamlalo = (jelenlegiIdo / 2000UL) % 2;

      if (lapozoSzamlalo == 0) {
        sor2 = "L:";
        if (fenySzazalek < 100) sor2 += " ";
        if (fenySzazalek < 10)  sor2 += " ";
        sor2 += String(fenySzazalek);
        sor2 += "% Kli:";

        if (futoBekapcsolva) sor2 += "FUT ";
        else if (hutoBekapcsolva) sor2 += "HUT ";
        else sor2 += "OK  ";
      }
      else {
        long hatralevoMs = etetesiIdokoz - (jelenlegiIdo - utolsoEtetesIdeje);
        if (hatralevoMs < 0) hatralevoMs = 0;

        int mp = hatralevoMs / 1000;

        sor2 = "Kov. etet: ";
        if (mp < 10) sor2 += "0";
        sor2 += String(mp);
        sor2 += "mp ";
      }

      lcdWrite(1, sor2);
    }
  }
}