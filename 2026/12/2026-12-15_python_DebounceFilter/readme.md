# DebounceFilter

## 概要

入力信号の一時的な変化を無視し、一定回数連続して
同じ値が入力された場合にのみ状態を更新する
デバウンスフィルタを実装してください。

## 実行環境

- Python 3.10以上
- 外部ライブラリ使用禁止

## 実装仕様

DebounceFilterクラスを実装してください。

### コンストラクタ

```python
def __init__(self, threshold: int, initial_state: bool = False):
```

- threshold：状態更新に必要な連続入力回数
- initial_state：初期状態
- thresholdが1未満の場合はValueErrorを送出する

### update

```python
def update(self, value: bool) -> bool:
```

- 入力値を受け取る
- 現在の確定状態と異なる値がthreshold回連続して
  入力された場合に確定状態を更新する
- 現在の確定状態と同じ値が入力された場合、
  連続回数をリセットする
- 現在の確定状態を返す

### get_state

```python
def get_state(self) -> bool:
```

現在の確定状態を返す。

### reset

```python
def reset(self) -> None:
```

確定状態をコンストラクタで指定した初期状態に戻し、
連続回数もリセットする。

## 実行例

```python
def main():
    debounce = DebounceFilter(threshold=3)

    inputs = [
        True, False, True,
        True, True, False,
        False, True, False,
        False, False
    ]

    for value in inputs:
        print(f"{value} -> {debounce.update(value)}")


if __name__ == "__main__":
    main()
```

## 期待される出力

```text
True -> False
False -> False
True -> False
True -> False
True -> True
False -> True
False -> True
True -> True
False -> True
False -> True
False -> False
```

## 制約

- updateの時間計算量はO(1)とする
- 空間計算量はO(1)とする
- 過去の入力値をリストなどに保存しない
