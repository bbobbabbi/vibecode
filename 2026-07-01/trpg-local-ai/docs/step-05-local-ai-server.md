# 5단계: 로컬 AI 서버 만들기

## 목표

C++ CLI 클라이언트와 Ollama 사이에 우리 서버를 둔다.

```text
C++ CLI
→ localhost:8080/chat
→ localhost:11434/api/generate
→ trpg
```

## 서버 역할

1. `/chat` 요청을 받는다.
2. 요청에서 `message` 값을 꺼낸다.
3. Ollama의 `trpg` 모델에게 질문한다.
4. `trpg` 모델이 없으면 `llama3.2:3b` 모델로 다시 질문한다.
5. Ollama 답변을 `answer`로 감싸서 클라이언트에 돌려준다.
6. 답변이 너무 길면 서버에서 20줄까지만 남긴다.

## 요청 구조

```json
{
  "message": "변수가 뭐야?"
}
```

## 응답 구조

```json
{
  "answer": "변수는 값을 저장하는 이름 붙은 공간입니다."
}
```

## 실행 순서

1. Ollama가 실행 중인지 확인한다.
2. `trpg` 모델이 있는지 확인한다.
3. Visual Studio에서 `server/TrpgLocalAiServer.sln`을 실행한다.
4. Visual Studio에서 `client/TrpgLocalAiClient.sln`을 실행한다.
5. 클라이언트 콘솔에 질문을 입력한다.

## 검증 방법

서버 창에 아래 문구가 보이면 서버 실행 성공이다.

```text
로컬 AI 서버를 시작합니다.
주소: http://localhost:8080/chat
```

클라이언트에서 아래처럼 입력한다.

```text
> 변수가 뭐야?
```

AI 답변이 출력되면 성공이다.

## 주의점

- 서버를 먼저 실행하고 클라이언트를 실행한다.
- Ollama도 실행 중이어야 한다.
- 이번 서버는 학습용 최소 서버다.
- JSON 처리는 단순한 형태만 처리한다.
- 모델이 너무 길게 답해도 서버가 답변을 최대 20줄로 한 번 더 제한한다.
- 기본 모델은 `trpg`이고, 이 모델이 없으면 `llama3.2:3b`로 대체한다.
- 대체 모델로 다시 요청하는 경우 첫 답변은 조금 더 오래 걸릴 수 있다.
