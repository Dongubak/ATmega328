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