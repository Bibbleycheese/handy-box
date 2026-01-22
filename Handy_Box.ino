/*********
  Andy Lakin-Hall - January 2026
  Based on code by Rui Santos
  Complete project details at https://randomnerdtutorials.com  
*********/

// Load Wi-Fi library
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>
#include <Servo.h>

Servo myservo;  // create Servo object to control a servo
int pos = 0;    // variable to store the servo position

// Replace with your network credentials
const char* ssid = "PLUSNET-6MCFW2";
const char* password = "xJKmDqNHkn6eFr";

int led = 18; // the PWM GPIO pin (A1) the LED is attached to
int servopin = 8; //the GPIO pin (A3) that the servo is connected to
int brightness = 0;  // how bright the LED is
int fadeAmount = 5;  // how many points to fade the LED by
bool servodir = true; //servo direction

// Set web server port number to 80
WiFiServer server(80);

// Variable to store the HTTP request
String header;

// How many internal neopixels do we have? some boards have more than one!
#define NUMPIXELS        1

Adafruit_NeoPixel pixels(NUMPIXELS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

// Auxiliar variables to store the current output state
String NeoPixelColor = "red";
String output26State = "off";


// Assign output variables to GPIO pins
const int output26 = 26;


// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0; 
// Define timeout time in milliseconds (example: 2000ms = 2s)
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);

// declare pin 18 to be an output for the LED:
  pinMode(led, OUTPUT);

// attaches the servo on pin A3 (GPIO8) to the Servo object
  myservo.attach(servopin);  
  
 #if defined(NEOPIXEL_POWER)
  // If this board has a power control pin, we must set it to output and high
  // in order to enable the NeoPixels. We put this in an #if defined so it can
  // be reused for other boards without compilation errors
  pinMode(NEOPIXEL_POWER, OUTPUT);
  digitalWrite(NEOPIXEL_POWER, HIGH);
#endif

  pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
  pixels.setBrightness(20); // not so bright
  // set color red
   pixels.fill(0xFF0000);
   pixels.show();

   // set the brightness the LED:
  //analogWrite(led, brightness);

  // Connect to Wi-Fi network with SSID and password
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  // Print local IP address and start web server
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop(){
  /*--for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    //myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(15);                       // waits 15 ms for the servo to reach the position
  }
  for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
    //myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(15);                       // waits 15 ms for the servo to reach the position
  }
  */

  //analogWrite(led, brightness);
  
  //Serial.println("output26State = " + output26State);
  if (output26State =="on") {
    if (servodir == true) {
      pos = pos + 1;
      if (pos >= 180) {
        servodir = false;
        }
      }
      else {
        pos = pos - 1;
        if (pos <= 0) {
          servodir = true;
        }
      }
    delay (15);
    myservo.write(pos);
  }
  
  
  WiFiClient client = server.available();   // Listen for incoming clients

  if (client) {                             // If a new client connects,
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("New Client.");          // print a message out in the serial port
    String currentLine = "";                // make a String to hold incoming data from the client
    while (client.connected() && currentTime - previousTime <= timeoutTime) {  // loop while the client's connected
      currentTime = millis();
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        header += c;
        if (c == '\n') {                    // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            // turns the GPIOs on and off
            if (header.indexOf("GET /26/on") >= 0) {
              Serial.println("NeoPixel green");
              output26State = "on";
              NeoPixelColor = "green";
              digitalWrite(led, HIGH);
              //digitalWrite(output26, HIGH);
              // set color green
              pixels.fill(0x00FF00);
              pixels.show();
                           
              

            } else if (header.indexOf("GET /26/off") >= 0) {
              Serial.println("NeoPixel red");
              output26State = "off";
              NeoPixelColor = "red";
              digitalWrite(led, LOW);
              // set color red
              pixels.fill(0xFF0000);
              pixels.show();

              //set led brightness 0
              //brightness = 0;

            } 

            // Display the HTML web page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            // CSS to style the on/off buttons 
            // Feel free to change the background-color and font-size attributes to fit your preferences
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;"); //sets the button colour when on
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println(".button2 {background-color: #AF4C50;}</style></head>"); //sets the button colour when off

            // Web Page Heading
            client.println("<body><h1>Welcome to The Handy Box</h1>");
            
            // Display current state, and ON/OFF buttons for NeoPixel  
            
            client.println("<p>The Handy Box is " + output26State + "</p>");
            // If the output26State is off, it displays the ON button       
            if (NeoPixelColor=="red") {
              client.println("<p><a href=\"/26/on\"><button class=\"button\">START WAVING</button></a></p>");
              client.println("<p>You should probably turn it on.</p>");
            } else {
              client.println("<p><a href=\"/26/off\"><button class=\"button button2\">STOP WAVING</button></a></p>");
              client.println("<p>You could turn it off</p>");
              
            } 
               
                        
            // The HTTP response ends with another blank line
            client.println();
            // Break out of the while loop
            break;
          } else { // if you got a newline, then clear currentLine
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }

  /*
  if (output26State == "off") {
    //set led brightness 0
    brightness = 0;
  } else {
    //do the fade
    // change the brightness for next time through the loop:
    brightness = brightness + fadeAmount;
    delay(10);

    // reverse the direction of the fading at the ends of the fade:
    if (brightness <= 0 || brightness >= 255) {
      fadeAmount = -fadeAmount;
      delay(10);

    }
  }
  */
}