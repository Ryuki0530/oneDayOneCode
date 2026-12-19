# TemplateEngine

## 使用言語
Java

## 所要時間
15～20分

## 概要
文字列に含まれるプレースホルダーを、Mapに登録された
値で置換する簡易テンプレートエンジンを実装せよ。

## 実装要件

TemplateEngineクラスを作成し、以下のメソッドを実装する。

public static String render(
    String template,
    Map<String, String> variables
)

1. ${key} 形式のプレースホルダーを検出する。
2. keyに対応する値がMapに存在する場合、その値に置換する。
3. Mapに存在しないキーは置換せず、そのまま残す。
4. 同一のプレースホルダーが複数存在する場合もすべて置換する。
5. 置換後の文字列を再帰的に置換する必要はない。

キーには半角英数字とアンダースコアのみを使用できる。
キーは1文字以上とする。

## 使用する標準ライブラリ

- java.util.Map
- java.util.regex.Pattern
- java.util.regex.Matcher

## 実行例

入力:

Map<String, String> variables = Map.of(
    "device", "ECU-01",
    "status", "ACTIVE",
    "cpu", "35%"
);

String template =
    "[${device}] Status: ${status}, CPU: ${cpu}, ID: ${id}";

System.out.println(
    TemplateEngine.render(template, variables)
);

期待出力:

[ECU-01] Status: ACTIVE, CPU: 35%, ID: ${id}

## 完了条件

- 複数のプレースホルダーを正しく置換できる。
- 未登録のキーがそのまま保持される。
- プレースホルダーが存在しない文字列も処理できる。
- 置換する値にドル記号やバックスラッシュが含まれても
  正しく処理できる。