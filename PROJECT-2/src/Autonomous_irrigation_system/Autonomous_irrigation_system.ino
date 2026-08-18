/*
   PROJECT 2: AUTONOMOUS IRRIGATION CONTROLLER
   ESP32 + Soil Moisture Sensor + 5V Relay + DC Pump

   SOIL MOISTURE SENSOR:
   VCC -> ESP32 3.3V
   GND -> ESP32 GND
   AO  -> ESP32 GPIO 34

   RELAY:
   VCC -> External regulated 5V (+)
   GND -> External 5V (-)
   IN  -> ESP32 GPIO 26

   IMPORTANT:
   External 5V (-) and ESP32 GND must be connected together.

   PUMP:
   Battery (+) -> Relay COM
   Relay NO    -> Pump (+)
   Pump (-)    -> Battery (-)

   NC -> Not connected
*/


//PIN REPRESENTATIONS

const int SOIL_SENSOR_PIN = 34;
const int RELAY_PIN = 26;


//SETTING THRESHOLD
const int DRY_THRESHOLD = 2300;
const int WET_THRESHOLD = 1700;


// ---------- RELAY LOGIC ----------
// AS THE RLAY IS ACTIVE LOW (FOR ACTIVE HIGH INVERSE LOGIC)
//
// LOW  = Relay ON
// HIGH = Relay OFF

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;


//PUMP

bool pumpState = false;


// START MAKING SETUP

void setup()
{
  Serial.begin(115200);

  pinMode(SOIL_SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Keep pump OFF when ESP32 starts
  digitalWrite(RELAY_PIN, RELAY_OFF);

  pumpState = false;

  Serial.println();
  Serial.println("========================================");
  Serial.println("   AUTOMATED IRRIGATION CONTROLLER");
  Serial.println("========================================");
  Serial.println("System Started");
  Serial.println();
}


// MAIN BODY

void loop()
{
  // Read analog soil moisture value
  int soilValue = analogRead(SOIL_SENSOR_PIN);

  Serial.print("Soil Moisture ADC Value: ");
  Serial.println(soilValue);


  // MAKING LOGIC

  if (soilValue > DRY_THRESHOLD)
  {
    // Soil is dry
    pumpState = true;
  }
  else if (soilValue < WET_THRESHOLD)
  {
    // Soil is wet
    pumpState = false;
  }

  // Between 1700 and 2300:
  // Keep the previous pump state.
  // This prevents rapid ON/OFF switching.


  // FOR CONTROL OF RELAY

  if (pumpState == true)
  {
    digitalWrite(RELAY_PIN, RELAY_ON);

    Serial.println("Soil Status : DRY");
    Serial.println("Relay       : ON");
    Serial.println("Pump        : ON");
  }
  else
  {
    digitalWrite(RELAY_PIN, RELAY_OFF);

    Serial.println("Soil Status : WET");
    Serial.println("Relay       : OFF");
    Serial.println("Pump        : OFF");
  }


  Serial.print("Dry Threshold: ");
  Serial.println(DRY_THRESHOLD);

  Serial.print("Wet Threshold: ");
  Serial.println(WET_THRESHOLD);

  Serial.println("----------------------------------------");

  delay(2000);
}