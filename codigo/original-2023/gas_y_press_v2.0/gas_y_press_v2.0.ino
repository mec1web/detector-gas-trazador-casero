#include "Nextion.h"
#define lm35Gas 13
//#define lm35Press 27


NexText t1Gas = NexText(0, 1, "t1");
//NexText t1Press = NexText(0, 2, "t1");
//NexText t2Aviso = NexText(0, 3, "t2");
NexProgressBar j0Gas = NexProgressBar(0, 2, "j0");
//NexProgressBar j1Press = NexProgressBar(0, 5, "j1");

//int lm35Gas = 13;
//int lm35Gasperc = 0;
//char buffer [100]={0};
//char buffer2 [100]={0};

void setup() {
  nexInit();
}

void loop() {

  //letura Gas
  float lecturaGas = analogRead(lm35Gas);
  lecturaGas = map(lecturaGas, 0, 4095, 0.0, 999);
  char conversionGas[10];
  dtostrf(lecturaGas, 3, 0, conversionGas);
  t1Gas.setText(conversionGas);

  //letura Press
  //float lecturaPress = analogRead(lm35Press);
  //lecturaPress = map(lecturaPress, 429, 4095, 0, 3900);

  //  variable para barra de progresso
  //int barPress = map(lecturaPress, 0, 3900, 0, 100);
  int barGas = map(lecturaGas, 0, 999, 0, 100);

  //char conversionPress[10];
  //dtostrf(lecturaPress / 1000, 4, 2, conversionPress);
  //t1Press.setText(conversionPress);
  //Barra de progresso
  //j1Press.setValue(barPress);
  j0Gas.setValue(barGas);

  //if (lecturaPress <= 3890) {
  //  t2Aviso.setText("");
  //}

  //if (lecturaPress >= 3900) {
  // t2Aviso.setText("Pressión máxima superada");
  //}
  delay(1000);
}