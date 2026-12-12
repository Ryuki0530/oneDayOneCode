# DebounceFilter

## 概要

センサやスイッチから取得される信号には、
ノイズによる一時的な状態変化が含まれる場合がある。

そこで、同じ入力値が一定回数連続して観測された場合にのみ、
出力状態を更新するデバウンスフィルタを実装せよ。

## 実装要件

DebounceFilterクラスを実装すること。

### コンストラクタ

```python
def __init__(self, threshold: int, initial_state: bool = False):
```

- threshold：状態変化を確定するために必要な連続入力回数
- initial_state：出力の初期状態
- thresholdが1未満の場合はValueErrorを送出する

### update

```python
def update(self, value: bool) -> bool:
```

入力信号を受け取り、フィルタ処理後の出力状態を返す。

- 現在の出力状態と異なる入力が連続してthreshold回
  観測された場合、出力状態を更新する。
- threshold回に達する前に現在の出力状態と同じ入力が
  観測された場合、連続回数をリセットする。
- 状態更新後も連続回数をリセットする。

### get_state

```python
def get_state(self) -> bool:
```

現在の出力状態を返す。

### reset

```python
def reset(self) -> None:
```

出力状態をコンストラクタで指定された初期状態に戻し、
連続回数をリセットする。

## 動作例

threshold = 3
initial_state = False

| 入力  | 出力  | 連続回数 |
|-------|-------|----------|
| False | False | 0        |
| True  | False | 1        |
| True  | False | 2        |
| False | False | 0        |
| True  | False | 1        |
| True  | False | 2        |
| True  | True  | 0        |
| False | True  | 1        |
| False | True  | 2        |
| False | False | 0        |

## 制約

- 外部ライブラリを使用しないこと。
- 過去の入力信号をリストなどに保存しないこと。
- updateの時間計算量をO(1)とすること。
- 空間計算量をO(1)とすること。

## テストコード

```python
if __name__ == "__main__":
    f = DebounceFilter(3)

    inputs = [
        False, True, True, False,
        True, True, True,
        False, False, False
    ]

    expected = [
        False, False, False, False,
        False, False, True,
        True, True, False
    ]

    results = [f.update(v) for v in inputs]

    assert results == expected
    assert f.get_state() is False

    f.update(True)
    f.update(True)
    f.update(True)

    assert f.get_state() is True

    f.reset()
    assert f.get_state() is False

    # 連続回数のリセット確認
    f.update(True)
    f.update(True)
    f.reset()
    assert f.update(True) is False

    # threshold = 1
    f2 = DebounceFilter(1)
    assert f2.update(True) is True
    assert f2.update(False) is False

    # 初期状態がTrueの場合
    f3 = DebounceFilter(2, True)
    assert f3.update(False) is True
    assert f3.update(False) is False
    f3.reset()
    assert f3.get_state() is True

    # 不正なthreshold
    try:
        DebounceFilter(0)
    except ValueError:
        pass
    else:
        raise AssertionError("ValueError expected")

    print("All tests passed!")
```