#include <Wire.h>
#include <ESP8266WiFi.h>
#include "time.h"
#include <NTPClient.h>
#include "WiFiUdp.h"
//#include <Adafruit_AM2315.h>
#include "Adafruit_HTU21DF.h"
#include "Adafruit_MCP9808.h"
#include <Adafruit_NeoPixel.h>

// Wifi network
const char* network = "";
const char* passphrase = "";

// NTP Server
const char* ntpServer = "pool.ntp.org";
//const long gmtOffsetSec = -18000;
const long gmtOffsetSec = 0;
const int daylightOffsetSec = 3600;

// Graphite Server
const uint16_t port = 2003;
const char * host = "10.10.10.102";

// Time settings
int epoch;

// NeoPixel
#define PIN 12
#define NUMPIXELS 1

WiFiUDP ntpUdp;
NTPClient timeClient(ntpUdp, ntpServer, gmtOffsetSec);
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

//Temperature Sensors
//Adafruit_AM2315 am2315;
Adafruit_HTU21DF htu = Adafruit_HTU21DF();
Adafruit_MCP9808 tempsensor = Adafruit_MCP9808();


void setup() {
  // put your setup code here, to run once:
  pixels.begin();
  pixels.setBrightness(64);
  Serial.begin(115200);
  
  // attach the channel to the GPIO to be controlled
  WiFi.begin(network, passphrase);
  //Serial.print("Waiting for WiFi...");
  
  while(WiFi.status() != WL_CONNECTED) {
      Serial.print(".");
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(255, 0, 0));
      pixels.show();
      delay(500);
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(0, 0, 255));
      pixels.show();
      delay(500);
  }

  Serial.println("");
  Serial.println("WiFi connected");
  // bool conn = true;
  // digitalWrite(wifiSignalPin, HIGH);
  Serial.println("IP address: ");
  String ipAddr = WiFi.localIP().toString();
  Serial.println(WiFi.localIP());
  //delay(10000);
  bool wifiConn = true;
  //if (! am2315.begin()) {
  //   Serial.println("2315 Sensor not found");
  //   while (1);
  //}
  if (!htu.begin()) {
    Serial.println("Couldn't find HTU sensor");
    while (1);
  }
  
  if (!tempsensor.begin(0x18)) {
    Serial.println("Couldn't find MCP9808! Check your connections and verify the address is correct.");
    while (1);
  }
  tempsensor.setResolution(3); // SUPER HIGH ACCURACY!
  timeClient.begin();
  Serial.println("Completed setup.");
}


void loop() {
  float temperature, humidity;
  timeClient.update();
  pixels.setBrightness(64);
  // put your main code here, to run repeatedly:
  epoch = timeClient.getEpochTime();
  // THIS IS AN ISSUE IN 2038!
  if (epoch > 1607795183){
    epoch = timeClient.getEpochTime();
    Serial.print("Epoch: ");
    Serial.println(epoch);
    //Serial.print("Epoch time: ");
    //Serial.println(epoch);
    delay(2000);
    tempsensor.wake();
   /* if (am2315.readTemperatureAndHumidity(&temperature, &humidity)) {
      String graphiteLineTemp;
      graphiteLineTemp.concat("test.am2315.temperature.celcius ");
      graphiteLineTemp.concat(temperature);
      graphiteLineTemp.concat(" ");
      graphiteLineTemp.concat(epoch);
      graphiteLineTemp.concat("\n");

      String graphiteLineHum;
      graphiteLineHum.concat("test.am2315.humidity.percent ");
      graphiteLineHum.concat(humidity);
      graphiteLineHum.concat(" ");
      graphiteLineHum.concat(epoch);
      graphiteLineHum.concat("\n");
      
      const char* graphiteStringTemp = graphiteLineTemp.c_str();
      const char* graphiteStringHum = graphiteLineHum.c_str();
      //WiFiUDP udp;
      //udp.beginPacket(host, udpPort);
      //udp.printf(graphiteString);
      //udp.endPacket();
      WiFiClient client;
      if (!client.connect(host, port)) {
        // Purple->Blue flash for error code
        Serial.println("Unable to connect to graphite server");
        pixels.clear();
        pixels.setPixelColor(0, pixels.Color(255, 0, 255));
        pixels.show();
        delay(500);
        pixels.clear();
        pixels.setPixelColor(0, pixels.Color(0, 0, 255));
        pixels.show();
        delay(500);
        return;
      }
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(0, 0, 0));
      pixels.show();
      client.print(graphiteStringTemp);
      client.print(graphiteStringHum);
      Serial.println(graphiteStringTemp);
      delay(100);
      pixels.setPixelColor(0, pixels.Color(0, 0, 255));
      pixels.show();
      
    } else {
      Serial.println("unable to read sensor: 2315");
    }
    */
    // Read and process the HTU sensor
    temperature = htu.readTemperature();
    humidity = htu.readHumidity();
    String graphiteLineTempHtu;
    graphiteLineTempHtu.concat("test.htu.temperature.celcius ");
    graphiteLineTempHtu.concat(temperature);
    graphiteLineTempHtu.concat(" ");
    graphiteLineTempHtu.concat(epoch);
    graphiteLineTempHtu.concat("\n");

    String graphiteLineHumHtu;
    graphiteLineHumHtu.concat("test.htu.humidity.percent ");
    graphiteLineHumHtu.concat(humidity);
    graphiteLineHumHtu.concat(" ");
    graphiteLineHumHtu.concat(epoch);
    graphiteLineHumHtu.concat("\n");
    
    const char* graphiteStringTempHtu = graphiteLineTempHtu.c_str();
    const char* graphiteStringHumHtu = graphiteLineHumHtu.c_str();
    //WiFiUDP udp;
    //udp.beginPacket(host, udpPort);
    //udp.printf(graphiteString);
    //udp.endPacket();
    WiFiClient client;
    if (!client.connect(host, port)) {
      // Purple->Blue flash for error code
      Serial.println("Unable to connect to graphite server");
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(255, 0, 255));
      pixels.show();
      delay(500);
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(0, 0, 255));
      pixels.show();
      delay(500);
      return;
    }
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.show();
    client.print(graphiteStringTempHtu);
    client.print(graphiteStringHumHtu);
    Serial.println(graphiteStringTempHtu);
    delay(100);
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show();

    // Read the MCP9808
    tempsensor.wake(); 
    temperature = tempsensor.readTempC();
    String graphiteLineTempMcp;
    graphiteLineTempMcp.concat("test.mcp.temperature.celcius ");
    graphiteLineTempMcp.concat(temperature);
    graphiteLineTempMcp.concat(" ");
    graphiteLineTempMcp.concat(epoch);
    graphiteLineTempMcp.concat("\n");

    const char* graphiteStringTempMcp = graphiteLineTempMcp.c_str();
    //WiFiUDP udp;
    //udp.beginPacket(host, udpPort);
    //udp.printf(graphiteString);
    //udp.endPacket();
    if (!client.connect(host, port)) {
      // Purple->Blue flash for error code
      Serial.println("Unable to connect to graphite server");
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(255, 0, 255));
      pixels.show();
      delay(500);
      pixels.clear();
      pixels.setPixelColor(0, pixels.Color(0, 0, 255));
      pixels.show();
      delay(500);
      return;
    }
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.show();
    client.print(graphiteStringTempMcp);
    Serial.println(graphiteStringTempMcp);
    delay(100);
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show();
    tempsensor.shutdown_wake(1);
    
  } else {
    // Blue->Green flash for error code
    Serial.println("Failed to obtain time");   
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));
    pixels.show();
    delay(500);
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show();
    delay(500);
    return;

  }
  
  
}
