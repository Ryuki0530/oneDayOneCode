# EventDispatcher

## 概要

イベントの発行者と受信者を分離するイベント通知システムを実装してください。

イベントの受信者は、受信したいイベントの種類を事前に登録します。
イベントが発行されると、その種類に対応する受信者にのみ通知が行われます。

Observerパターンを意識し、発行者が受信者の具体的な実装に依存しない構造にしてください。

## 開発環境

- 言語：Java
- OS：Windows 11
- エディタ：VSCode
- 外部ライブラリ：使用禁止

## 実装要件

### 1. EventListenerインターフェース

イベントを受信するためのインターフェースを定義してください。

```java
interface EventListener {
    void onEvent(String eventType, String message);
}
```

### 2. EventDispatcherクラス

以下のメソッドを実装してください。

#### subscribe

```java
public void subscribe(String eventType, EventListener listener)
```

指定されたイベントの種類に受信者を登録します。

同一イベントへの同一インスタンスの重複登録は禁止します。

#### unsubscribe

```java
public boolean unsubscribe(String eventType, EventListener listener)
```

指定された受信者の登録を解除します。

- 解除に成功した場合：true
- 登録されていなかった場合：false

#### publish

```java
public void publish(String eventType, String message)
```

指定されたイベントの種類に登録されているすべての受信者に通知します。

通知は登録順に行ってください。

受信者が存在しない場合は何も行いません。

#### listenerCount

```java
public int listenerCount(String eventType)
```

指定されたイベントに登録されている受信者の数を返します。

#### clear

```java
public void clear(String eventType)
```

指定されたイベントに登録されているすべての受信者を解除します。

## 実行例

```java
public class Main {
    public static void main(String[] args) {
        EventDispatcher dispatcher = new EventDispatcher();

        EventListener logger = (type, message) -> {
            System.out.println("[LOG] " + type + ": " + message);
        };

        EventListener monitor = (type, message) -> {
            System.out.println("[MONITOR] " + message);
        };

        dispatcher.subscribe("ERROR", logger);
        dispatcher.subscribe("ERROR", monitor);
        dispatcher.subscribe("INFO", logger);

        // 重複登録
        dispatcher.subscribe("ERROR", logger);

        dispatcher.publish("ERROR", "Communication failed");
        dispatcher.publish("INFO", "System started");

        System.out.println(dispatcher.listenerCount("ERROR"));

        dispatcher.unsubscribe("ERROR", logger);

        dispatcher.publish("ERROR", "Connection lost");

        dispatcher.clear("ERROR");

        System.out.println(dispatcher.listenerCount("ERROR"));

        dispatcher.publish("UNKNOWN", "Unknown event");
    }
}
```

## 期待される出力

```text
[LOG] ERROR: Communication failed
[MONITOR] Communication failed
[LOG] INFO: System started
2
[MONITOR] Connection lost
0
```

## 制約

- 同一の受信者を異なるイベントに登録できること。
- 同一イベントへの重複登録を防止すること。
- 通知順序は受信者の登録順とすること。
- 存在しないイベントを操作しても例外が発生しないこと。
- 引数にnullが渡されるケースは考慮しなくてよい。
- マルチスレッド環境への対応は不要とする。
- 通知中の受信者の追加・削除は基本課題では考慮しなくてよい。


## 学習目標

- Observerパターンの理解
- イベント駆動型アーキテクチャの理解
- インターフェースによる疎結合化
- ラムダ式の活用
- MapとSetを組み合わせたデータ管理
- コールバック処理の理解