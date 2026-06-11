////////////////////////////////////////////////////////////////////////
// Arduino Bluetooth Interface with Mindwave
//
// This is example code provided by NeuroSky, Inc. and is provided
// license free.
//
// This modification allows view data trough serial monitor
// Lozano Ramirez Angel Ivan
// Mexico  2.07.2021
////////////////////////////////////////////////////////////////////////

#include <SoftwareSerial.h>
SoftwareSerial BT(0, 1);  //Rx/Tx

#define LED 13
#define BAUDRATE 57600
#define DEBUGOUTPUT 0

boolean piekDetected = false;

int Data[512] = { 0 };
int i = 0, n = 0;
int PiekP, PiekM;
long piekTime = 0;
// int payloadLength = 0;         //Repetido
// byte payloadData[64] = { 0 };  // Repetido
// byte poorQuality = 200;        // Variable repetida distinto valor

// checksum variables
byte generatedChecksum = 0;
byte checksum = 0;
int payloadLength = 0;
byte payloadData[64] = { 0 };
byte poorQuality = 0;
byte attention = 0;
byte meditation = 0;

// system variables
long lastReceivedPacket = 0;
boolean bigPacket = false;

//Variables carrito
const int PinIN1 = 4;
const int PinIN2 = 5;
const int PinIN3 = 6;
const int PinIN4 = 7;


//////////////////////////
// Microprocessor Setup //
//////////////////////////
void setup() {
  // configuración de los pines como salida
  pinMode(PinIN1, OUTPUT);
  pinMode(PinIN2, OUTPUT);
  pinMode(PinIN3, OUTPUT);
  pinMode(PinIN4, OUTPUT);
  pinMode(LED, OUTPUT);
  BT.begin(BAUDRATE);      // Software serial port  (ATMEGA328P)
  Serial.begin(BAUDRATE);  // USB
}

////////////////////////////////
// Read data from Serial UART //
////////////////////////////////
byte ReadOneByte() {
  int ByteRead;
  while (!BT.available())
    ;
  ByteRead = BT.read();

#if DEBUGOUTPUT
  Serial.print((char)ByteRead);  // echo the same byte out the USB serial (for debug purposes)
#endif

  return ByteRead;
}

/////////////
//MAIN LOOP//
/////////////
void loop() {
  // Look for sync bytes
  if (ReadOneByte() == 170) {
    if (ReadOneByte() == 170) {
      payloadLength = ReadOneByte();
      if (payloadLength > 169)  //Payload length can not be greater than 169
        return;

      generatedChecksum = 0;
      for (int i = 0; i < payloadLength; i++) {
        payloadData[i] = ReadOneByte();  //Read payload into memory
        generatedChecksum += payloadData[i];
      }

      checksum = ReadOneByte();                     //Read checksum byte from stream
      generatedChecksum = 255 - generatedChecksum;  //Take one's compliment of generated checksum

      if (checksum == generatedChecksum) {

        poorQuality = 200;
        attention = 0;
        meditation = 0;

        for (int i = 0; i < payloadLength; i++) {  // Parse the payload
          switch (payloadData[i]) {
            case 2:
              i++;
              poorQuality = payloadData[i];
              bigPacket = true;
              break;
            case 4:
              i++;
              attention = payloadData[i];
              break;
            case 5:
              i++;
              meditation = payloadData[i];
              break;
            case 0x80:
              i = i + 3;
              break;
            case 0x83:
              i = i + 25;
              break;
            default:
              break;
          }  // switch
        }    // for loop

#if !DEBUGOUTPUT
        // *** Add your code here ***
        if (bigPacket) {
          if (poorQuality == 0) digitalWrite(LED, HIGH);
          else digitalWrite(LED, LOW);
          Serial.print("Attention: ");
          Serial.print(attention);
          Serial.print("\n");
        }
#endif
        bigPacket = false;
      } else {
        // Checksum Error
      }  // end if else for checksum
    }    // end if read 0xAA byte
    long Hilf = 0;
    if (i >= 512)

      i = 0;
    if (ReadOneByte() == 170 && ReadOneByte() == 170)

    {

      payloadLength = ReadOneByte();

      if (payloadLength == 4)

      {

        if (ReadOneByte() == 128 && ReadOneByte() == 2)

        {

          Hilf = ((long)ReadOneByte() * 256 + (long)ReadOneByte());

          if (Hilf > 32767)

            Hilf -= (long)(65535);

          Data[i] = (int)Hilf;
          ReadOneByte();
          PiekP += Data[(512 + i - 71) % 512];

          PiekP -= Data[(512 + i - 50 - 71) % 512];
          if ((PiekP > 3000) && (Data[(512 + i - 70) % 512] < 0) && (PiekP < 13000))

          {

            if (millis() - piekTime > 100)

            {
              PiekM = 0;



              for (int j = 1; j <= 70; j++)

                PiekM += (int)(Data[(512 + i + j - 70) % 512]);


              if (PiekM < -3000 && PiekM > -11000) {
                if ((millis() - piekTime) < 600) n++;
                else n = 1;
                if (poorQuality == 0) digitalWrite(6, HIGH);
                else digitalWrite(6, LOW);

                piekTime = millis();

                piekDetected = true;
              }
            }
          }

          i++;



          if (DEBUGOUTPUT && i == 512)

          {

            for (int j = 0; j < 512; j++)

            {
              Data[j];

              Serial.print(Data[j]);

              Serial.print(";");
            }

            Serial.println("");
          }
        }

      }

      else if (payloadLength < 170) {

        for (int k = 1; k < payloadLength; k++)

          if (ReadOneByte() == 2) poorQuality = ReadOneByte();
      }
    }

    if ((millis() - piekTime) > 700 && piekDetected == true) Serial.println(n), piekDetected = false;

  }  // end if read 0xAA byte
}

//Función para avanzar
void Avanzar() {
  digitalWrite(PinIN1, LOW);
  digitalWrite(PinIN2, HIGH);
  digitalWrite(PinIN3, HIGH);
  digitalWrite(PinIN4, LOW);
}

//Función para frenar el carrito
void Frenar() {
  digitalWrite(PinIN1, LOW);
  digitalWrite(PinIN2, LOW);
  digitalWrite(PinIN3, LOW);
  digitalWrite(PinIN4, LOW);
}

//Función para ir de reversa
void Atras() {
  digitalWrite(PinIN1, HIGH);
  digitalWrite(PinIN2, LOW);
  digitalWrite(PinIN3, LOW);
  digitalWrite(PinIN4, HIGH);
}

void Derecha() {
  digitalWrite(PinIN1, LOW);
  digitalWrite(PinIN2, HIGH);
  digitalWrite(PinIN3, LOW);
  digitalWrite(PinIN4, LOW);
}
void Izquierda() {
  digitalWrite(PinIN1, LOW);
  digitalWrite(PinIN2, LOW);
  digitalWrite(PinIN3, HIGH);
  digitalWrite(PinIN4, LOW);
}
