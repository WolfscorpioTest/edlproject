// This is the Blues example that uses a micro-controller to send fake sensor data to the Blues dashboard in the cloud. 
// It employs the NotecardPseudoSensor library.
// It uses Blues Cygnet board
// Monitor the activity on the Serial port; WORKS fine with ESP32 WiFi card over I2C. Occasionally it retransmits but data find their way on the Notehub;
// Check the FakeSensor Data on under the Events Tab. 
// Connect a USB cable to the carrier port and monitor the activity of the Nortecard using Chrome and Blues Terminal.
// Use the USB programming cable and Arduino or Platform IO to monitor the activity of the I2C channel from the microcontroller to the Notecard
// AGA 04/05/25 

#include <Arduino.h>
#include <Notecard.h>
#include <NotecardPseudoSensor.h>

using namespace blues;

#define usbSerial Serial
#define productUID "com.gmail.andreou.iotlabs:myfirstwifiproject"

// put function declarations here:
Notecard notecard;
NotecardPseudoSensor sensor(notecard);

void setup() {
  // put your setup code here, to run once:
  // delays are in milliseconds
  delay(2500);
usbSerial.begin(115200);
// I2C is the default. Used to be Flaky with the ESP32 card; in the latest version (04/05/25) this problem seems to be solved so we do not
// need the Serial connection below. 
notecard.begin(); // Comment this if you want to use Serial connnection. 
// Serial connection uses this. Works well when doing this and I do not have to do anything to connect on the MicroMod boards!!
// notecard.begin(Serial1,9600);

notecard.setDebugOutputStream(usbSerial);

J *req = notecard.newRequest("hub.set");
JAddStringToObject(req, "product", productUID);
JAddStringToObject(req, "mode", "continuous");
notecard.sendRequest(req);

}

void loop() {
  // put your main code here, to run repeatedly:
float temperature = sensor.temp();
float humidity = sensor.humidity();

usbSerial.print("Temperature = ");
usbSerial.print(temperature);
usbSerial.println(" *C");
usbSerial.print("Humidity = ");
usbSerial.print(humidity);
usbSerial.println(" %");

// send sensor readings to the Notecard
  J *req = notecard.newRequest("note.add");
  if (req != NULL)
  {
    JAddStringToObject(req, "file", "sensors.qo");
    JAddBoolToObject(req, "sync", true);
    J *body = JAddObjectToObject(req, "body");
    if (body)
    {
      JAddNumberToObject(body, "temp", temperature);
      JAddNumberToObject(body, "humidity", humidity);
    }
    notecard.sendRequest(req);
  }

//delay(15000); // 15000 milliseconds = 15 seconds interval
delay(30000); // 30sec interval

}
