# B 포트를 이용한 LED점멸

## 실험 계획

PB0:3 포트에 연결된 LED를 PC0:1에 연결된 스위치로 점등함

| PC0 | PC1 | PB0 | PB1 | PB2 | PB3 |
| --- | --- | --- | --- | --- | --- |
| 0   | 0   | 0   | 0   | 0   | 1   |
| 0   | 1   | 0   | 0   | 1   | 0   |
| 1   | 0   | 0   | 1   | 0   | 0   |
| 1   | 1   | 1   | 0   | 0   | 0   |

## 절차

내부 풀업 저항을 사용하지 않고 구현한다.

### Port B Data Register

![alt text](img/port_b_data_register.png)

### Port B Direction Register

![alt text](img/port_b_direction_register.png)

### Port C Data Register

![alt text](img/port_c_data_register.png)

### Port C Direction Register

![alt text](img/port_c_direction_register.png)

## 내부풀업 관련 데이터 시트부분

![alt text](/img/port_pin_configurations.png)

 DDxn이 0이고 PORTxn이 1이며 PUD가 0이면 내부풀업이 사용됨

## 회로

![alt text](/img/exp1_circuit.JPG)

## 코드

```c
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
```

## 실험 결과 및 고찰

> 데이터 입출력 방향을 결정 할 수 있다. 이는 Data Direction Register를 조정한다.
> 데이터 출력을 결정할 수 있다. 이는 Data Register를 조정한다.
> 입력된 디지털 값을 읽을 수 있다. 이는 PINx를 통해 조회한다.

회로상에서는 풀업저항을 이용했지만 내부 풀업 저항을 이용하여 구현할 수 있다. 이는 내부 풀업 관련 데이터시트를 확인하면 된다.


# Internal Pull-Up Register를 사용하여 스위치 구현하기

## 내부 풀업 관련 데이터 시트 자료

![alt text](img/port_pin_configurations.png)

> DDRx를 0 그리고 PORTx를 1, PUD를 0으로 하면 내부 풀업을 사용할 수 있다.

## 내부 풀업 저항 자료

![alt text](/img/internalpullup.png)

## 내부 풀업을 반영한 회로

![alt text](img/internal_pullup.JPG)

## 실험 결과 및 고찰

> 내부 풀업 저항을 사용하기 위해서는 해당 입력포트에 대해서 PORTx 값을 1로 토클해준다.
> 내부 풀업을 스위치와 직접 입력이 연결되는 식이다.