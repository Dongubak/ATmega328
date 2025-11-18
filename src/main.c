#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

#define SW0 PC0
#define SW1 PC1

#define LED0 PB0
#define LED1 PB1
#define LED2 PB2
#define LED3 PB3

int main(void)
{
  DDRB |= (1 << DDB0) | (1 << DDB1) | (1 << DDB2) | (1 << DDB3);
  DDRC &= (~(1 << DDC0)) & (~(1 << DDC1));
  PORTC |= (1 << DDC0) | (1 << DDC1);

  while (1)
  {
    if (!(PINC & (1 << SW0)))
    {
      if (!(PINC & (1 << SW1)))
      {
        PORTB = (1 << PB0);
        _delay_ms(100);
      }
      else
      {
        PORTB = (1 << PB1);
        _delay_ms(100);
      }
    }
    else
    {
      if (!(PINC & (1 << SW1)))
      {
        PORTB = (1 << PB2);
        _delay_ms(100);
      }
      else
      {
        PORTB = (1 << PB3);
        _delay_ms(100);
      }
    }
  }

  return 0;
}
