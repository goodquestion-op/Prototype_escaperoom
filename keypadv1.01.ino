#include <Keypad.h>
#include <Servo.h>
#define Password_Length 9

Servo myservo;


char Data[Password_Length];
char Master[Password_Length] ="123A456#";
byte data_count = 0, master_count = 0;
bool Pass_is_good;
char customKey;

const int LOCK = 10;
const int LED2 = 13;
const int LED_green = 11;
const byte ROWS = 4; // four rows
const byte COLS = 4; //four columns  

char keys[ROWS][COLS] = {
  { '1', '2', '3', 'A'},
  { '4', '5', '6', 'B'},
  { '7','8','9','C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3,2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


void setup() {
  Serial.begin(9600);
  pinMode(LED_green, OUTPUT);
  pinMode(LED2, OUTPUT);
  myservo.attach(LOCK);
  myservo.write(0);
}

void loop() {   
  char key = keypad.getKey();
  
  if(key){
    Data[data_count] = key;
    Serial.print(Data[data_count]);
    digitalWrite(LED_green,HIGH);
    // Serial.print("key : ");
    // Serial.println(key);
    data_count++;
    delay(500);
  }
  if(data_count == Password_Length-1){
    Serial.println("              ");
    if(!strcmp(Data, Master)){
      Serial.println("CORRECT");
      digitalWrite(LED2,HIGH);
      delay(2000);
      digitalWrite(LED2,LOW);
      clearData();
      myservo.write(90);
    }
    else{
      Serial.println("INCORRECT");
      clearData();
      Serial.println("              ");
    }


  }
  digitalWrite(LED_green,LOW);
}

void clearData(){
  while(data_count !=0){
    Data[data_count--] = 0;

  }
  return;
}
