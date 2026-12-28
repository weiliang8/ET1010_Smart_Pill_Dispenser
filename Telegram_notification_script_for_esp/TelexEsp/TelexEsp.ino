#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

const char* ssid = "<REPLACE_WIFI_SSID>";
const char* password = "<REPLACE_WIFI_PASSWORD>";

// Initialize Telegram BOT
#define BOTtoken "<REPLACE_TELEGRAM_TOKEN>"  // your Bot Token (Get from Botfather)


#define CHAT_ID "<REPLACE_FIXED_CHAT_ID>"
int count=0;


X509List cert(TELEGRAM_CERTIFICATE_ROOT);
WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

const int S1 = 14;
bool Status_S1 = false;

const int S2 = 12;
bool Status_S2 = false;


// Indicates when motion is detected
void ICACHE_RAM_ATTR detectsS1() {
  Status_S1 = true;
}

// Indicates when motion is detected
void ICACHE_RAM_ATTR detectsS2() {
  Status_S2 = true;
}

void setup() {
  Serial.begin(115200);
  configTime(0, 0, "pool.ntp.org");      // get UTC time via NTP
  client.setTrustAnchors(&cert); // Add root certificate for api.telegram.org
  
  pinMode(S1, INPUT);
  attachInterrupt(digitalPinToInterrupt(S1), detectsS1, RISING);
  
  pinMode(S2, INPUT);
  attachInterrupt(digitalPinToInterrupt(S2), detectsS2, RISING);

  // Attempt to connect to Wifi network:
  Serial.print("Connecting Wifi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  bot.sendMessage(CHAT_ID, "Bot started up", "");
}

void loop() {
  Serial.println(Status_S1);
  Serial.print(Status_S2);
  if(!Status_S1 && Status_S2 && count == 0){
    bot.sendMessage(CHAT_ID, "Medicine not taken\n\n-From Smart Pill Dispenser", "");  
    Serial.println("low"); 
    Status_S1=false;
    Status_S2=false;
    count+=1;
  }else{
    if (!Status_S1 && Status_S2)count=0;
  }
  if(Status_S1 && !Status_S2 && count == 0){
    bot.sendMessage(CHAT_ID, "Pill is running low\n\n-From Smart Pill Dispenser", "");
    Serial.println("not taken");
    Status_S1=false;
    Status_S2=false;
    count+=1;
  } else{
    if (Status_S1 && !Status_S2)count=0;
  }
  if(Status_S1 && Status_S2 && count == 0){
    bot.sendMessage(CHAT_ID, "The pill cartridge is empty, please refill pill now\n\n-From Smart Pill Dispenser", "");
    Serial.println("empty");
    Status_S1=false;
    Status_S2=false;
    count+=1;
  } else{
    if (Status_S1 && Status_S2)count=0;
  }
}
