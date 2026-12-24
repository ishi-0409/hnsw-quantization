```
hnsw-thesis/
├── README.md
├── build/ コンパイル済みバイナリ(Git管理外)
├── data/ ダウンロードしたデータセット(.hdf5等・Git管理外)
├── include/ 自作のヘッダ(sq_space.hなど)
├── indexes/ 生成したインデックス(index.bin等・Git管理外)
├── results/ perf stat log, perf.data, CSV, graphなど
├── scripts/ perf計測実行,ログ集計,グラフ化スクリプト
├── src/ 自作のソース(bench_vec.cppなど)
└── third-party/ 
    └── hnswlib cloneした公式リポジトリ本体(基本変更しない)
```
