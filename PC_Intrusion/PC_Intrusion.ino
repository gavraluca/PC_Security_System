#include <avr/io.h>
#include <avr/interrupt.h>

#define THRESHOLD 400

bool silentMode = false;


void ini_ADC()
{
  ADMUX = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}


uint16_t read_ADC(uint8_t channel)
{
  ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
  ADCSRA |= (1 << ADSC);
  while(ADCSRA & (1 << ADSC));
  return ADC;
}

void setup()
{
  DDRB |= (1 << DDB0);
  Serial.begin(9600);
  ini_ADC();
}


void loop()
{

  if (Serial.available() > 0) {
    char c = Serial.read();
    if(c == 'S') silentMode = true;
    if (c == 'A') silentMode = false;
  }
  
  uint16_t ldr_value = read_ADC(0);
  if(ldr_value < THRESHOLD)
  {
    PORTB |= (1 << PORTB0);
    Serial.println("TAMPERING DETECTED !");

  if(!silentMode){
        PORTB |= (1 << PORTB0);
    }
    
    
    for(volatile long i = 0; i<100000 ; i++);

    PORTB &= ~(1 << PORTB0);
    

  }
}
