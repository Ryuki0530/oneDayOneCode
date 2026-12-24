# Nested Configuration Merger

使用言語: Python
目安時間: 20分
使用ライブラリ: 標準ライブラリのみ

## 課題

入れ子構造を持つ2つの辞書を再帰的に結合する関数を実装してください。

アプリケーションのデフォルト設定に、ユーザー独自の設定を適用する
処理を想定します。

## 実装要件

以下の関数を実装してください。

- merge_config(base: dict, override: dict) -> dict

結合処理は以下の規則に従うものとします。

1. overrideにのみ存在するキーは追加する。
2. 両方に存在するキーの値が辞書の場合、再帰的に結合する。
3. それ以外の場合はoverride側の値を優先する。
4. リストは要素単位で結合せず、リスト全体を上書きする。
5. 元の2つの辞書は変更しない。

## 入力例

base = {
    "network": {
        "host": "localhost",
        "port": 8080
    },
    "debug": False,
    "devices": ["front", "rear"]
}

override = {
    "network": {
        "port": 9000,
        "timeout": 3
    },
    "debug": True,
    "devices": ["wrist"]
}

## 期待する出力

{
    "network": {
        "host": "localhost",
        "port": 9000,
        "timeout": 3
    },
    "debug": True,
    "devices": ["wrist"]
}

## 完了条件

- 任意の深さの入れ子構造に対応できること。
- 空の辞書を渡しても正常に動作すること。
- 同じキーで値の型が異なる場合も正常に上書きできること。
- 結合後の辞書を変更しても元の辞書に影響しないこと。

## 学習ポイント

- 再帰処理
- isinstance()による型判定
- シャローコピーとディープコピーの違い
- 非破壊的なデータ操作