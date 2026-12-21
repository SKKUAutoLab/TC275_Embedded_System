# TC275D SKKU Application Software

성균관대학교 Automation Lab에서 Infineon AURIX TC27x(TC275D)용으로 작성한 애플리케이션 소프트웨어입니다.

## 포함 범위

| 포함 | 제외 (Infineon 배포물, 연구실 BASIC 프로젝트에서 복사) |
|---|---|
| `0_Src/0_AppSw/Tricore/` | `0_Src/4_McHal/` (iLLD) |
| | `0_Src/1_SrvSw/` (Service SW) |
| | `0_Src/0_AppSw/Config/` (프레임워크 설정) |
| | `1_ToolEnv/`, `Makefile` (빌드 프레임워크) |

## 폴더 구조

```
0_Src/0_AppSw/Tricore/
├── Main/                     코어별 진입점 (Cpu0/1/2_Main.c)
├── Application/              코어·주기별 실행 함수(Runn00~21), CAN DB 설정
├── System/
│   ├── Service_Handler/      주기 태스크(Timed_Trigger), 인터럽트 처리(Event_Trigger)
│   ├── Systems/              시스템 로그 출력, 멀티코어 동기화(Barrier)
│   ├── UserInterface/        LCD 터치 GUI
│   ├── System_Configuration  시스템 초기 설정
│   └── System_ISR_Priority.h 인터럽트 우선순위 정의
└── Device_Driver/
    ├── Device_Interface/     장치 단위 API (ADC, CAN, ETH, GUI, LCD, LED, 푸시버튼,
    │                         PWM, SD카드, 초음파 센서, TFT 터치, Wi-Fi, Dynamixel)
    ├── Driver_Communication/ 통신 드라이버 (CAN, FlexRay(ERAY), Ethernet, QSPI, UART)
    ├── Driver_IO/            입출력 드라이버 (ADC, GPIO, PWM, 외부 인터럽트(SCU ERU))
    ├── Driver_System/        멀티코어 및 STM 타이머 태스크 설정
    └── Library/              큐 자료구조, 폰트, 변환 함수, gPTP(시간 동기화), IPv4, S19
```

## 개발 환경

| 항목 | 버전 |
|---|---|
| MCU | Infineon AURIX TC27x D-Step (TC275D) |
| HAL | Infineon iLLD 1.0.0.8.0 + Infineon Software Framework |
| 컴파일러 | HighTec GCC for TriCore v4.9.1.0 (`Gnuc` 툴체인, 라이선스 필요) |
| 빌드 | Infineon Software Framework make 파일 |
| 디버거 | PLS UDE 4.10 |
| 소스 인코딩 | UTF-8 (BOM 없음) |

> Eclipse(HighTec IDE)에서 한글 주석이 깨져 보이면 `Window > Preferences > General > Workspace > Text file encoding`을 `UTF-8`로 바꾸세요.

## 빌드

이 저장소만으로는 빌드되지 않습니다.
연구실 BASIC 프로젝트의 `0_Src/0_AppSw/Tricore` 폴더를 이 저장소의 폴더로 바꿔서 빌드하세요.
HighTec 컴파일러 라이선스가 필요합니다.

## 라이선스 및 출처 표기

- 다음 파일은 Infineon 템플릿 또는 iLLD 데모에서 출발해 연구실에서 고친 파일입니다. 파일 머리말의 Infineon 저작권 문구는 그대로 둡니다.
  `Main/Cpu0_Main.c`, `Main/Cpu1_Main.c`, `Main/Cpu2_Main.c`, `Main/CpuX_Main.h`,
  `System/System_ISR_Priority.h`, `Device_Driver/Driver_IO/Peripherals_PWM.c`, `Peripherals_PWM.h`
- 그 밖의 파일 작성자는 각 파일 머리말에 적혀 있습니다.
