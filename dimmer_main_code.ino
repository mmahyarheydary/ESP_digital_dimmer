#define ZCD_PIN 15
volatile int counting = 0;
unsigned long lasttime = 0;

void IRAM_ATTR handelcounting() {
  counting++;
}

void setup() {
  Serial.begin(115200);
  pinMode(ZCD_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ZCD_PIN), handelcounting, FALLING);
}

void loop() {
  if (millis() - lasttime >= 1000) {
    lasttime = millis();
    Serial.print("تعداد عبور از صفر: ");
    Serial.println(counting);

    counting = 0;
  }
}