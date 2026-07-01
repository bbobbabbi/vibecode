# 3단계: C++ CLI 클라이언트

## 목표

Visual Studio에서 실행되는 C++ 콘솔 프로그램을 만든다.

이번 단계에서는 HTTP 연결을 하지 않는다.
사용자 입력을 받고, 서버로 보낼 함수 자리만 만든다.

## 파일 구조

```text
2026-07-01/
  trpg-local-ai/
    client/
      TrpgLocalAiClient.sln
      TrpgLocalAiClient.vcxproj
      main.cpp
    docs/
      step-03-cli-client.md
```

## 최소 기능

1. 프로그램 시작 안내를 출력한다.
2. 사용자의 문장을 입력받는다.
3. 빈 입력이면 다시 입력받는다.
4. `exit`를 입력하면 종료한다.
5. 그 외 입력은 `SendMessageToServer` 함수로 보낸다.

## 실행 방법

1. Visual Studio를 연다.
2. `client/TrpgLocalAiClient.sln` 파일을 연다.
3. `Ctrl + F5`로 실행한다.
4. 콘솔에서 문장을 입력한다.

## 검증 방법

아래처럼 입력한다.

```text
> 변수가 뭐야?
```

아래처럼 출력되면 성공이다.

```text
[서버로 보낼 메시지] 변수가 뭐야?
```

아래처럼 입력하면 프로그램이 종료된다.

```text
> exit
```

## 주의점

- 아직 실제 AI 서버와 연결하지 않는다.
- `SendMessageToServer` 함수는 다음 단계에서 HTTP 요청을 보내도록 바꾼다.
- 문서는 UTF-8로 작성한다.
- 콘솔 한글 출력을 위해 프로그램 시작 시 콘솔 입력과 출력을 UTF-8로 맞춘다.
