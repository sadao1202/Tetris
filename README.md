# tetris

シンプルなテトリス C++ 実装

## ビルド要件

- 任意フォルダに展開した MinGW-w64（gcc 13 以降）

## ビルド手順

1. MinGW-w64 をダウンロードして任意フォルダ（例：`C:\tools\mingw64`）へ展開
2. 環境変数 `PATH` に `C:\tools\mingw64\bin` を追加
3. cmd を起動してプロジェクトフォルダへ移動
   ```bash
   g++ -O2 -std=c++17 -static -o tetris.exe tetris.cpp
   ```
4. 出力された exe ファイルを実行

## 申し送り事項

- cmd じゃないとコンパイルできない
- 文字コードの問題で、#を使わざるを得ないため、使いにくい
