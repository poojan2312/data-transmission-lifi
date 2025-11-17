#define TRANSMIT_LED 12
#define SAMPLING_TIME 5

String text;
bool led_state = false;
bool transmit_data = true;
int bytes_counter = 20;
int total_bytes;


void setup() {
  
Serial.begin(9600);
  pinMode(TRANSMIT_LED, OUTPUT);
  text="Hello World";
}

void loop() {
  if(Serial.available())
  {
    text=Serial.readString();
    text.trim();
    Serial.println(text);
    text.concat("\n");
   
  }

   
  
 total_bytes = text.length();
  while (transmit_data)
  {
    transmit_byte(text[total_bytes - bytes_counter]);
    bytes_counter--;
    if (bytes_counter == 0)
    {
      transmit_data = false;
    }
    //delay(100);
  }
  transmit_data = true;
  bytes_counter = total_bytes;
  delay(1000);
}

// Transmitter's REVISED transmit_byte() - MUST BE USED
void transmit_byte(char data_byte)
{
  // 1. Start Bit (LOW)
  digitalWrite(TRANSMIT_LED, LOW);
  delay(SAMPLING_TIME); 
  
  // 2. Data Bits (LSB first)
  for (int i = 0; i < 8; i++)
  {
    digitalWrite(TRANSMIT_LED, (data_byte >> i) & 0x01); 
    delay(SAMPLING_TIME); 
  }
  
  // 3. Stop Bit (HIGH)
  digitalWrite(TRANSMIT_LED, HIGH); 
  delay(SAMPLING_TIME); // CRITICAL: Stop Bit duration
}