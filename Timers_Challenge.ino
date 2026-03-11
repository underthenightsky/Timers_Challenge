TimerHandle_t timer =NULL;

void TimerCallBack(TimerHandle_t timer){
  if ((uint32_t) pvTimerGetTimerID(timer) ==0){
    digitalWrite(2,HIGH);
  }
}

void setup() {
  Serial.begin(300);
  pinMode(2,OUTPUT);

  // put your setup code here, to run once:
  timer = xTimerCreate("timer",
  pdMS_TO_TICKS(5000),
  pdTRUE,
  (void *)0,
  TimerCallBack
  );
  if(timer != NULL){
    xTimerStart(timer,portMAX_DELAY);
    Serial.println("Timers Created");    
  }
  else{
    Serial.println("Timers Not Created");
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available()>0){
    char receivedChar = Serial.read(); // Read the incoming character
    digitalWrite(2,LOW);
    Serial.print("Received: ");
    Serial.println(receivedChar);
    xTimerStart(timer,portMAX_DELAY);
  }
  else{

  }
}
