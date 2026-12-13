# EventBus

## 概要

イベントの発行者（Publisher）と購読者（Subscriber）を
疎結合にするためのイベント配送システムを実装せよ。

発行者は購読者の存在を直接意識することなく、
EventBusを介してイベントを通知できるものとする。

## 実装要件

EventBusクラスを実装し、以下のメソッドを提供せよ。

### 1. subscribe

```java
public <T> void subscribe(
    Class<T> eventType,
    Consumer<T> listener
)
```

指定された型のイベントに対するリスナーを登録する。

- 同じイベント型に複数のリスナーを登録できる。
- 同一のリスナーインスタンスの重複登録は禁止する。
- リスナーの実行順序は登録順とする。

### 2. unsubscribe

```java
public <T> boolean unsubscribe(
    Class<T> eventType,
    Consumer<T> listener
)
```

指定されたリスナーの登録を解除する。

- 解除に成功した場合はtrueを返す。
- 登録されていない場合はfalseを返す。

### 3. publish

```java
public void publish(Object event)
```

イベントを発行し、対応するすべてのリスナーを実行する。

- イベントの実行時のクラスに基づいて配送先を決定する。
- 親クラスやインターフェースへの配送は行わない。
- 対応するリスナーが存在しない場合は何もしない。
- イベントの配送は同期的に行う。
- リスナーの実行中に例外が発生した場合は、
  その例外を呼び出し元へ伝播させる。

### 4. subscriberCount

```java
public int subscriberCount(Class<?> eventType)
```

指定されたイベント型に登録されている
リスナーの数を返す。

登録されていない場合は0を返す。

### 5. clear

```java
public void clear()
```

すべてのイベント型のリスナー登録を解除する。

## 動作確認

```java
import java.util.function.Consumer;

public class Main {
    public static void main(String[] args) {
        EventBus bus = new EventBus();

        Consumer<String> logger =
            message -> System.out.println("Log: " + message);

        Consumer<String> monitor =
            message -> System.out.println("Monitor: " + message);

        Consumer<Integer> sensor =
            value -> System.out.println("Sensor: " + value);

        bus.subscribe(String.class, logger);
        bus.subscribe(String.class, monitor);
        bus.subscribe(Integer.class, sensor);

        // 重複登録
        bus.subscribe(String.class, logger);

        bus.publish("System started");
        bus.publish(42);

        System.out.println(bus.subscriberCount(String.class));

        System.out.println(
            bus.unsubscribe(String.class, logger)
        );

        bus.publish("System stopped");

        System.out.println(
            bus.unsubscribe(String.class, logger)
        );

        bus.clear();

        System.out.println(bus.subscriberCount(String.class));

        bus.publish("No subscribers");
    }
}
```

## 期待される出力

```text
Log: System started
Monitor: System started
Sensor: 42
2
true
Monitor: System stopped
false
0
```

## 制約

- Java標準ライブラリのみ使用可能。
- 外部のイベント配送ライブラリは使用禁止。
- リフレクションによるメソッド探索は使用禁止。
- nullの入力は考慮しなくてよい。
- マルチスレッド環境は考慮しなくてよい。
- リスナー実行中の登録・登録解除は考慮しなくてよい。

