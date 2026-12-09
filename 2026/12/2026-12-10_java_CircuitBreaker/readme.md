# CircuitBreaker

## 概要

外部サービスの呼び出しにおける連続した失敗を検知し、
一時的に呼び出しを遮断するCircuitBreakerクラスを実装してください。

## 状態の定義

enumを使用して、以下の3つの状態を定義してください。

| 状態 | 説明 |
| --- | --- |
| CLOSED | 通常状態。呼び出しを許可する |
| OPEN | 障害状態。呼び出しを拒否する |
| HALF_OPEN | 復旧確認状態。試験的な呼び出しを1回だけ許可する |

## 実装するクラス

```java
public class CircuitBreaker {
    public CircuitBreaker(int failureThreshold, long recoveryTimeoutMs);

    public boolean allowRequest(long currentTime);

    public void recordSuccess();

    public void recordFailure(long currentTime);

    public State getState();

    public int getFailureCount();
}
```

## 仕様

### コンストラクタ

- failureThreshold：連続失敗の許容上限
- recoveryTimeoutMs：呼び出しを遮断する時間（ミリ秒）
- 初期状態はCLOSEDとする
- 初期失敗回数は0とする
- 引数が0以下の場合はIllegalArgumentExceptionを送出する

### allowRequest()

- CLOSEDの場合はtrueを返す
- OPENの場合、遮断時間が経過していなければfalseを返す
- OPENの場合、遮断時間が経過していればHALF_OPENへ遷移し、
  trueを返す
- HALF_OPENの場合はfalseを返す

### recordSuccess()

- CLOSEDの場合は連続失敗回数を0に戻す
- HALF_OPENの場合はCLOSEDへ遷移し、失敗回数を0に戻す
- OPENの場合は何もしない

### recordFailure()

- CLOSEDの場合は連続失敗回数を1増加させる
- 失敗回数がfailureThreshold以上になった場合、
  OPENへ遷移し、遷移時刻を記録する
- HALF_OPENの場合は直ちにOPENへ戻り、
  遮断開始時刻を更新する
- OPENの場合は何もしない

### getState()

現在の状態を返す。

### getFailureCount()

現在の連続失敗回数を返す。
HALF_OPENで失敗した場合も1増加させる。

## 実行例

```java
public class Main {
    public static void main(String[] args) {
        CircuitBreaker cb = new CircuitBreaker(3, 1000);

        System.out.println(cb.getState());          // CLOSED

        cb.recordFailure(0);
        cb.recordFailure(100);
        cb.recordFailure(200);

        System.out.println(cb.getState());          // OPEN
        System.out.println(cb.getFailureCount());   // 3
        System.out.println(cb.allowRequest(500));   // false

        System.out.println(cb.allowRequest(1200));  // true
        System.out.println(cb.getState());          // HALF_OPEN
        System.out.println(cb.allowRequest(1201));  // false

        cb.recordFailure(1300);

        System.out.println(cb.getState());          // OPEN
        System.out.println(cb.allowRequest(2000));  // false
        System.out.println(cb.allowRequest(2300));  // true

        cb.recordSuccess();

        System.out.println(cb.getState());          // CLOSED
        System.out.println(cb.getFailureCount());   // 0
        System.out.println(cb.allowRequest(2400));  // true
    }
}
```

## 制約

- 外部ライブラリを使用しないこと
- 状態管理にはenumを使用すること
- 時刻はミリ秒単位のlong型として扱うこと
- 時刻は単調非減少で与えられるものとする
- 呼び出し結果は許可されたリクエストに対してのみ通知される
  ものとする
- マルチスレッドへの対応は不要とする