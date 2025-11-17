// #include<LiquidCrystal_I2C.h>
#define LDR_PIN A3
#define SAMPLING_TIME 5

// LiquidCrystal_I2C lcd(0x27, 16, 2);

bool previous_state = true;
bool current_state = true;
char buff[64];

void setup() {
  Serial.begin(9600);
  // lcd.init();    
  // lcd.backlight();
  // lcd.clear();
}

void loop() {
  current_state = get_ldr();
  if (!current_state && previous_state) {
    sprintf(buff, "%c", get_byte());
    Serial.print(buff);
    // lcd.print(buff);
    // if (strcmp(buff, "#") == 0){
    //   lcd.clear();
    // }
  }
  previous_state = current_state;
}

bool get_ldr() {
  bool val = analogRead(LDR_PIN) > 390 ? true : false;
  return val;
}

char get_byte()
{
  char data_byte = 0;
  delay(SAMPLING_TIME * 1.5);
  for (int i = 0; i < 8; i++)
  {
    data_byte = data_byte | (char)get_ldr() << i;
    delay(SAMPLING_TIME);
  }
  return data_byte;
}
