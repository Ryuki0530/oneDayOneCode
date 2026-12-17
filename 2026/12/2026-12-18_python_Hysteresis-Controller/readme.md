# Hysteresis Controller

## 概要

センサーデータを入力として受け取り、ヒステリシスを
利用してON/OFF状態を管理するクラスを実装せよ。

通常の閾値判定では、入力値が閾値付近で変動すると、
ON/OFFが頻繁に切り替わる問題が発生する。

そこで、ONへの遷移とOFFへの遷移に異なる閾値を
設定することで、状態を安定させる。

## 実装要件

HysteresisControllerクラスを実装せよ。

### 1. コンストラクタ

```python
def __init__(self, lower: float, upper: float):
```

- lowerを下限閾値とする。
- upperを上限閾値とする。
- 初期状態はFalse（OFF）とする。
- lower >= upperの場合はValueErrorを発生させる。

### 2. update

```python
def update(self, value: float) -> bool:
```

入力値に応じて内部状態を更新し、更新後の状態を返す。

- value >= upperの場合、True（ON）にする。
- value <= lowerの場合、False（OFF）にする。
- それ以外の場合、現在の状態を維持する。

### 3. get_state

```python
def get_state(self) -> bool:
```

現在の内部状態を返す。

### 4. reset

```python
def reset(self) -> None:
```

内部状態をFalse（OFF）に戻す。

## 動作確認

```python
def main():
    controller = HysteresisController(40, 60)

    values = [30, 50, 60, 55, 45, 40, 50, 65, 59]

    for value in values:
        print(f"{value}: {controller.update(value)}")

    controller.reset()
    print(controller.get_state())


if __name__ == "__main__":
    main()
```

## 期待される出力

```text
30: False
50: False
60: True
55: True
45: True
40: False
50: False
65: True
59: True
False
```

## 制約

- 外部ライブラリを使用しないこと。
- 過去の入力値を配列などに保存しないこと。
- updateの時間計算量をO(1)とすること。
- 空間計算量をO(1)とすること。

## 発展課題（任意）

- 状態が切り替わった回数を取得する機能を追加する。
- 初期状態をコンストラクタで指定できるようにする。
- 動作中に閾値を変更する機能を追加する。