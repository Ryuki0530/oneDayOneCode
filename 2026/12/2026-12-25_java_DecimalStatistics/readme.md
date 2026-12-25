# DecimalStatistics の実装

## 使用言語
Java

## 想定所要時間
15〜20分

## 課題概要
浮動小数点数の丸め誤差を回避しながら、数値データの
合計値と平均値を計算するDecimalStatisticsクラスを実装する。

## 実装するメソッド

- void add(String value)
  - 文字列として受け取った数値を追加する。

- BigDecimal getSum()
  - 登録された数値の合計値を返す。

- BigDecimal getAverage(int scale)
  - 登録された数値の平均値を返す。
  - scaleで小数点以下の桁数を指定する。

- int getCount()
  - 登録された数値の個数を返す。

- void clear()
  - 登録されたデータを初期化する。

## 実装要件

1. 数値演算にはBigDecimalを使用する。
2. doubleやfloatを経由した数値変換は禁止する。
3. 平均値の丸めにはRoundingMode.HALF_UPを使用する。
4. データが存在しない場合、平均値の取得時に
   IllegalStateExceptionを発生させる。
5. 数値の合計と個数のみを保持し、全入力値は保存しない。

## 実行例

add("0.1")
add("0.2")
add("0.4")

getSum()       -> 0.7
getAverage(2)  -> 0.23
getAverage(4)  -> 0.2333
getCount()     -> 3

clear()

getSum()       -> 0
getCount()     -> 0
getAverage(2)  -> IllegalStateException

## 学習ポイント

- BigDecimalによる正確な十進数演算
- イミュータブルなオブジェクトの扱い
- 除算時の丸め処理
- 最小限の状態保持による集計処理

## 完了条件

mainメソッドを作成し、実行例の動作を確認すること。