int CountDown = 0;
int Mode = 1;
int relayPin = 13; // relay IN connected to D13

void setup() {
  Serial.begin(9600);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // start with relay OFF
}

void loop() {
  if (Serial.available() > 0)
  {
    String CMD = Serial.readStringUntil('\n');

    if (Mode == 0)
    {
      Serial.println("R98"); // Busy
      return;
    }

    if (CMD == "C10") 
    {
      digitalWrite(relayPin, HIGH);  // turn relay ON
      Mode = 0;
      Serial.println("R10"); // Command success
    }
    else
    {
      Serial.println("R99"); // Invalid command
    }
  }

  switch (Mode) 
  {
    case 0:
      CountDown++;
      delay(1000);
      break;

    case 1:
      digitalWrite(relayPin, LOW); // keep relay OFF
      break;
  }

  if (CountDown >= 30 && Mode == 0)
  {
    Mode = 1;
    CountDown = 0;
    digitalWrite(relayPin, LOW); // turn relay OFF after 30 seconds
    Serial.println("R11");
  }
}
