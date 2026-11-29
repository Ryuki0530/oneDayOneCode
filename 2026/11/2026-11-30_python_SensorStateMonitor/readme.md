# SensorStateMonitor

## 概要

センサーから逐次入力される測定値に基づいて、
システムの状態を管理するクラス `SensorStateMonitor` を実装せよ。

状態管理には有限状態機械（FSM）を使用する。

また、測定値が閾値付近で変動した際に状態遷移が頻発することを
防ぐため、ヒステリシスを導入すること。

## 状態の定義

以下の3種類の状態を定義する。

| 状態 | 意味 |
|---|---|
| NORMAL | 正常状態 |
| WARNING | 警告状態 |
| ERROR | 異常状態 |

初期状態は NORMAL とする。

## 状態遷移条件

| 現在の状態 | 測定値 | 遷移先 |
|---|---|---|
| NORMAL | 80以上 | ERROR |
| NORMAL | 50以上80未満 | WARNING |
| WARNING | 80以上 | ERROR |
| WARNING | 40以下 | NORMAL |
| ERROR | 40以下 | NORMAL |
| ERROR | 40超70以下 | WARNING |

いずれの条件にも該当しない場合は、現在の状態を維持する。

## 実装要件

### SensorStateMonitor()

コンストラクタ。

初期状態を NORMAL に設定する。
状態遷移履歴を保持するためのデータ構造を初期化する。

### update(value: float) -> SensorState

測定値を受け取り、状態遷移条件に従って状態を更新する。

更新後の状態を返す。

状態が変化した場合のみ、以下の形式で履歴を記録する。

(old_state, new_state, value)

### get_state() -> SensorState

現在の状態を返す。

### get_history() -> list

これまでの状態遷移履歴をリストとして返す。

返されたリストを外部から変更しても、
クラス内部の履歴に影響しないようにすること。

### reset() -> None

状態を NORMAL に戻し、状態遷移履歴をすべて削除する。

## 実行例

```python
monitor = SensorStateMonitor()

values = [30, 50, 48, 45, 40, 85, 75, 70, 35]

for value in values:
    state = monitor.update(value)
    print(value, state.name)

print("History:")

for old, new, value in monitor.get_history():
    print(old.name, "->", new.name, value)
```

## 期待される出力

```text
30 NORMAL
50 WARNING
48 WARNING
45 WARNING
40 NORMAL
85 ERROR
75 ERROR
70 WARNING
35 NORMAL
History:
NORMAL -> WARNING 50
WARNING -> NORMAL 40
NORMAL -> ERROR 85
ERROR -> WARNING 70
WARNING -> NORMAL 35
```

## 制約

- 状態の定義には enum.Enum を使用すること。
- 測定値は有限の実数とする。
- 外部ライブラリは使用しないこと。
- update() の時間計算量は償却 O(1) とする。
- 状態が変化しなかった場合は履歴に記録しないこと。
