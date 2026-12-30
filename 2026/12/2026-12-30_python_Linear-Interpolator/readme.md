# Linear Interpolator（線形補間）

使用言語：Python
想定時間：15〜20分

## 問題

離散的に取得された時系列データから、指定された時刻の値を
線形補間によって推定するクラスを実装してください。

## 実装要件

LinearInterpolatorクラスを作成し、以下のメソッドを実装すること。

- __init__(self, samples: list[tuple[float, float]])
  時刻と測定値の組を受け取り、時刻の昇順に保持する。

- interpolate(self, timestamp: float) -> float
  指定された時刻の測定値を線形補間によって求める。

## 補間式

y = y1 + (y2 - y1) * (t - t1) / (t2 - t1)

t  : 指定時刻
t1 : 指定時刻の直前の測定時刻
t2 : 指定時刻の直後の測定時刻
y1 : t1における測定値
y2 : t2における測定値

## 入力例

samples = [
    (0, 10),
    (10, 30),
    (20, 40),
    (30, 60)
]

interpolator = LinearInterpolator(samples)

print(interpolator.interpolate(5))
print(interpolator.interpolate(15))
print(interpolator.interpolate(25))
print(interpolator.interpolate(10))

## 期待出力

20.0
35.0
50.0
30.0

## 制約・完了条件

- 測定時刻と指定時刻が一致する場合は元の測定値を返す。
- 測定時刻の範囲外を指定した場合はValueErrorを送出する。
- データが2件未満、または測定時刻が重複している場合は
  初期化時にValueErrorを送出する。
- 入力リストを直接変更しない。
- 外部ライブラリは使用しない。