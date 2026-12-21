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

## 빌드 방법

### 준비물

| 준비물 | 구하는 곳 |
|---|---|
| Infineon 프레임워크 (`Makefile`, `1_ToolEnv`, `0_Src/1_SrvSw`, `0_Src/4_McHal`, `0_Src/0_AppSw/Config`) | 연구실 SVN의 BASIC 프로젝트에서 복사합니다. iLLD 1.0.0.8.0은 오래된 버전이라 Infineon에서 새로 받기 어렵습니다. |
| HighTec GCC for TriCore v4.9.1.0 | HighTec 설치 파일. 기본 설치 위치는 `C:\HIGHTEC\toolchains\tricore\v4.9.1.0-infineon-2.0`입니다. |
| HighTec 컴파일러 라이선스 | [HighTec Free TriCore Entry Tool Chain](https://free-entry-toolchain.hightec-rt.com/)에서 신청하면 라이선스 파일(`.lic`)이 메일로 옵니다. 이 파일을 `C:\HIGHTEC\licenses`에 넣습니다. 무료 라이선스는 기한(약 1년)이 있고, 만료되면 `license check: No valid license!` 오류로 컴파일이 되지 않습니다. |

### 순서

1. 연구실 BASIC 프로젝트에서 위 프레임워크 파일을 복사해 빌드용 폴더를 만듭니다.
   BASIC의 `2_Out`, `.svn`, `0_Src/0_AppSw/Tricore`는 복사하지 않습니다.
   ```
   <빌드 폴더>/
   ├── Makefile
   ├── 1_ToolEnv/
   └── 0_Src/
       ├── 1_SrvSw/
       ├── 4_McHal/
       └── 0_AppSw/
           ├── Config/
           └── Tricore/   ← 2단계에서 이 저장소의 폴더를 넣음
   ```
2. 이 저장소의 `0_Src/0_AppSw/Tricore` 폴더를 같은 위치에 복사합니다.
3. 컴파일러 경로를 확인합니다. 설치 위치가 다르면 `1_ToolEnv/0_Build/1_Config/CfgCompiler_Gnuc.mk`의 아래 줄을 고칩니다.
   ```
   TOOLCHAIN_DIR_MAIN:=C:\HIGHTEC\toolchains\tricore\v4.9.1.0-infineon-2.0
   ```
   툴체인 선택(`TOOL_CHAIN_MAIN:=Gnuc`)은 `1_ToolEnv/0_Build/1_Config/ConfigPrj.mk`에 이미 설정돼 있습니다.
4. 빌드 폴더에서 아래 명령을 실행합니다. Git Bash에서 실행해 확인했습니다.
   ```
   make -j4 -f 1_ToolEnv/0_Build/9_Make/0_Src.mk ExeTargets PROJ_NAME=TC275D_SKKU_Beta
   ```
   결과물은 `2_Out/Gnuc/TC275D_SKKU_Beta_Tricore.elf`와 `.map`입니다.

### 주의 사항

- **`make all`은 쓰지 마세요.** 최상위 `Makefile`의 `make all`은 make 파일을 새로 만드는 Infineon PHP 도구(`BINUTILS_PATH` 환경 변수)가 설치돼 있어야 합니다.
  없으면 `/../php/php: No such file or directory` 오류로 바로 멈춥니다.
  위 4단계 명령은 BASIC에 이미 만들어져 있는 make 파일(`1_ToolEnv/0_Build/9_Make`)을 그대로 사용합니다.
- **`.c` 파일을 추가하거나 지우면** 위 명령에 반영되지 않습니다. 이미 만들어진 make 파일이 소스 파일 목록을 그대로 담고 있기 때문입니다.
  이때는 PHP 도구가 있는 환경에서 make 파일을 다시 만들거나, 아래 두 곳에 직접 추가·삭제해야 합니다.
  - `1_ToolEnv/0_Build/9_Make/<해당 폴더>/*.mk`
  - `1_ToolEnv/0_Build/9_Make/mainObjFileList.opt`
- 이 절차는 2026-12 기준으로 컴파일이 시작되는 단계까지 확인했습니다. 확인한 PC의 컴파일러 라이선스가 만료돼서, `.elf`가 끝까지 만들어지는 것은 아직 확인하지 못했습니다.

### 연구실 BASIC 대신 새 Infineon 템플릿을 쓸 때만

연구실 BASIC에는 이미 반영돼 있는 수정입니다. 새 템플릿을 쓰면 `0_Src/0_AppSw/Config/Common`의 두 파일을 아래와 같이 고쳐야 합니다.

**Ifx_Cfg.h**: 소프트웨어 방식 인터럽트 관리를 켭니다. 이 코드는 `IfxCpu_Irq_installInterruptHandler()`로 인터럽트를 등록하므로 꼭 필요합니다.
```c
#define IFX_USE_SW_MANAGED_INT    1
```

**Configuration.h**: 인터럽트 우선순위 헤더 이름이 바뀌었으므로 include를 바꿉니다.
```c
// #include "ConfigurationIsr.h"
#include "System_ISR_Priority.h"
```

## 라이선스 및 출처 표기

- 다음 파일은 Infineon 템플릿 또는 iLLD 데모에서 출발해 연구실에서 고친 파일입니다. 파일 머리말의 Infineon 저작권 문구는 그대로 둡니다.
  `Main/Cpu0_Main.c`, `Main/Cpu1_Main.c`, `Main/Cpu2_Main.c`, `Main/CpuX_Main.h`,
  `System/System_ISR_Priority.h`, `Device_Driver/Driver_IO/Peripherals_PWM.c`, `Peripherals_PWM.h`
- 그 밖의 파일 작성자는 각 파일 머리말에 적혀 있습니다.
