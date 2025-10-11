const int pecho = 3;     //la pata echo del CI va al pin 2
const int ptrig = 2;     //la pata trigger del CI va al pin 3
const int piezo = 4;     //el piezo al pin 13
int duracion, distancia; //para calcular distancia
void setup()
{
    Serial.begin(9600);     //inicia el puerto
    pinMode(pecho, INPUT);  //define el pin 2 como entrada (pecho)
    pinMode(ptrig, OUTPUT); //define el pin 3 como salida (ptrig)
}
void loop()
{
    digitalWrite(ptrig, LOW); //al comenzar el loop el trigger debe estar en LOW
    delay(2);
    digitalWrite(ptrig, HIGH); //genera el pulso de trigger por 0,01 ms
    delay(0.01);
    digitalWrite(ptrig, LOW);
    duracion = pulseIn(pecho, HIGH);    //tiempo de ida y vuelta en microsegundos
    distancia = (duracion / 2) * 0.034; //distancia al objeto en c
    delay(2);                           //para darle tiempo
    if ((distancia >= 500) || (distancia < 0))
    {                                 //si la distancia es mayor de 5 m
        Serial.println("----------"); //... o menor a 0 no mide nada
    }
    else
    {
        Serial.print(distancia);
        Serial.println(" cm");
        if (distancia <= 20)
        {
            tone(piezo, 261.63, 50);
            delay(map(distancia, 2, 20, 50, 600));
        }
    }
}// Performance optimizations
