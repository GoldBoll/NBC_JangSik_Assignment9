# NumberBaseball — 멀티플레이 숫자 야구 게임 (9번 과제)

서버-클라이언트 구조의 멀티플레이 숫자 야구. 서버가 1~9 중복 없는 3자리 비밀 숫자를 생성하고,
플레이어는 3번 기회 안에 먼저 맞히면 승리한다. Unreal Engine 5 · C++.

## 🎬 시연 영상

https://github.com/user-attachments/assets/6f59fd7f-574d-4a0b-a9b0-5067de300c1f

## 규칙

- 판정: **S**(자리+숫자 일치) / **B**(숫자만 일치) / **OUT**(없음). 예: `1S1B`, `OUT`, `3S`(정답).
- 한 플레이어당 기회 **3번**. 잘못된 입력(문자/0/중복/자리수)은 **기회 차감 없이 재입력**.
- 먼저 `3S` 달성 시 승리. 전원 소진 + 정답자 없으면 무승부. 종료 후 일정 시간 뒤 자동 재시작.

## 멀티플레이 설계

| 클래스 | 역할 | 권한 |
|---|---|---|
| `ANBGameMode` | 정답 생성·검증·판정·승패·리셋 (규칙 단일 소유자) | 서버 전용 |
| `ANBGameState` | 게임 단계(Phase)·승자 + 채팅/공지 NetMulticast | 서버 권위, 전 클라 복제 |
| `ANBPlayerState` | 시도수(CurrentTries/MaxTries)·최근 판정(LastResult) | 서버 권위, 전 클라 복제 |
| `ANBPlayerController` | UMG 입력 → Server RPC, 본인 안내 Client RPC | 클라+서버 미러 |
| `ANBHUD` | 게임/결과 위젯 생성 | 각 클라 |
| `UNBGameWidget` / `UNBResultWidget` | 입력·로그·시도수 / 승패 공지 | 각 클라 |

- **정답(SecretNumbers)은 비복제** — 서버 메모리에만 보관(치팅 방지), Output Log로만 확인.
- 입력은 항상 Server RPC로 올려 **서버가 단독 판정**, 결과는 Replication(상태) + NetMulticast(공지)로 전파.

## 네트워크 구현 포인트

- **RPC 3종** — 입력/채팅은 `Server RPC`(`ServerSubmitGuess` *WithValidation*, `ServerSendChat`),
  본인 전용 안내는 `Client RPC`(`ClientNotify`), 채팅·결과·리셋 방송은 `NetMulticast`.
- **상태 복제** — `DOREPLIFETIME`으로 Phase·Winner·시도수·판정 결과를 복제,
  `ReplicatedUsing = OnRep_*`으로 클라 위젯을 갱신.
- **권위 가드** — 상태를 바꾸는 모든 경로는 `HasAuthority()`로 서버에서만 실행.
- **복제 타이밍 대응** — 클라에서 PlayerState 복제가 HUD 생성보다 늦게 도착하는 문제를,
  `Timer`로 바인딩을 재시도하고 구독 직후 현재 값으로 1회 즉시 갱신해 해결.
- **비동기 처리** — `Multicast Delegate`로 채팅/판정 이벤트를 위젯에 전달, `FTimerHandle`로
  승부 종료 후 자동 재시작(`ScheduleRestart` → `ResetGame`)을 구동.

## 프로젝트 구조

```
Source/NumberBaseball/
├─ Core/
│  ├─ NBGameMode      정답 생성·판정·승패·리셋 (서버 권위)
│  ├─ NBGameState     Phase·Winner 복제 + 채팅/공지 Multicast
│  ├─ NBPlayerState   시도수·판정 결과 복제
│  ├─ NBPlayerController  입력→Server RPC, Client RPC 안내
│  └─ NBHUD           위젯 생성
├─ UI/
│  ├─ NBGameWidget    입력·채팅 로그·시도수
│  └─ NBResultWidget  승패 공지
└─ NumberBaseballTypes.h  게임 단계(ENBGamePhase) 등 공용 타입
```

## 빌드 / 실행

1. `NumberBaseball.uproject` 우클릭 → Generate Visual Studio project files
2. Development Editor 빌드
3. PIE 실행: Net Mode = **Play As Listen Server**, Number of Players = **2**
4. 두 창에서 각각 3자리 숫자를 입력해 먼저 `3S`를 맞히면 승리
