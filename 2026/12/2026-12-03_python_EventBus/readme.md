# EventBus

## 概要

イベントの発行と購読を管理する EventBus クラスを実装してください。

EventBus は、イベントの発行元と処理側を直接結び付けることなく、
イベント名を介してコールバック関数を実行する仕組みです。

1つのイベントに対して複数のコールバック関数を登録できるものとします。

## 実行環境

- Windows 11
- VSCode
- Python 3.10以上
- 外部ライブラリ使用禁止

## 実装要件

EventBus クラスに以下のメソッドを実装してください。

### 1. subscribe(event_name, callback)

指定されたイベントにコールバック関数を登録します。

- 1つのイベントに複数の関数を登録できること。
- 同一イベントへの同一関数の重複登録は禁止すること。
- コールバック関数の登録順序を保持すること。
- 同一関数を異なるイベントに登録することは許可する。

### 2. unsubscribe(event_name, callback) -> bool

指定されたイベントからコールバック関数を解除します。

- 解除に成功した場合は True を返す。
- イベントまたは関数が存在しない場合は False を返す。
- 登録されている関数がなくなったイベントは削除する。

### 3. publish(event_name, *args, **kwargs) -> int

指定されたイベントを発行します。

- 登録されている関数を登録順に実行する。
- 受け取った引数を各コールバック関数に渡す。
- 実行したコールバック関数の数を返す。
- 未登録のイベントの場合は 0 を返す。

コールバック関数内で発生する例外については、
今回は特別な処理を行わず、呼び出し元へ伝播させてよい。

### 4. subscriber_count(event_name) -> int

指定されたイベントに登録されている関数の数を返します。

未登録のイベントの場合は 0 を返します。

### 5. clear(event_name=None) -> None

コールバック関数の登録を解除します。

- イベント名が指定された場合、そのイベントのみ削除する。
- イベント名が None の場合、すべてのイベントを削除する。
- 存在しないイベントが指定されても例外を発生させない。

## 実行例

```python
def display_temperature(value):
    print(f"Temperature: {value}")


def check_temperature(value):
    if value > 80:
        print("WARNING: High temperature")


bus = EventBus()

bus.subscribe("temperature", display_temperature)
bus.subscribe("temperature", check_temperature)

print(bus.subscriber_count("temperature"))

print(bus.publish("temperature", 85))

print(bus.unsubscribe("temperature", check_temperature))

print(bus.publish("temperature", 90))

print(bus.publish("unknown"))

bus.clear()

print(bus.subscriber_count("temperature"))
```

## 期待される出力

```text
2
Temperature: 85
WARNING: High temperature
2
True
Temperature: 90
1
0
0
```

## テスト項目

以下のケースについて正常に動作することを確認してください。

- 単一のコールバック関数の登録と実行
- 複数のコールバック関数の登録と順次実行
- 同一関数の重複登録の防止
- 異なるイベントへの同一関数の登録
- 存在しないイベントの発行
- 存在しないコールバック関数の登録解除
- 位置引数およびキーワード引数の受け渡し
- 特定イベントのみの削除
- 全イベントの削除

## 発展課題（任意）

### コールバック関数の実行中における登録変更

コールバック関数自身が unsubscribe() を呼び出す場合や、
新しいコールバック関数を subscribe() する場合について考えてください。

publish() の実行開始時点で登録されていた関数のみを
今回の実行対象とするように実装してください。

実行中の登録変更は、次回の publish() から反映されるものとします。