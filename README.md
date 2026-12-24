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

# ビルドと実行
コマンドはすべてリポジトリ直下で実行する（インデックスの保存先が相対パス `indexes/hnsw.bin` のため）。

## 初回セットアップ
```bash
make setup    # hnswlib を third-party/hnswlib に clone し、build/ indexes/ results/ を作成
```

## ビルド
```bash
make          # build/build_index と build/bench_search をビルド（変更があったものだけ）
make clean    # ビルドしたバイナリを削除
```
- コンパイルオプション: `-O3 -march=native -std=c++17`
- `include/` のヘッダを変更した場合も自動で再ビルドされる

## 実行
```bash
make index           # インデックスを作成 → indexes/hnsw.bin
make search          # 検索して Recall / 検索時間 / QPS を表示（ef=10）
make search EF=50    # ef を指定して検索
```
- `make index` は、データやパラメータ（`include/sample_data.h` の dim, M など）を変えたときだけやり直せばよい
- 現在のデータは乱数（`sample_data::generate()`、seed 47）で、登録した点自身をクエリとして recall@1 を計算している

## perf 計測
```bash
make perf            # 検索ループだけを perf stat で計測（ef=10）
make perf EF=50      # ef を指定
```
- 結果は `results/perf_search_ef<EF>_<日時>.log` に保存される
- 計測イベントを変える場合: `EVENTS=cycles:u,instructions:u make perf`
- 仕組み: `perf stat -D -1 --control fifo:...` でカウンタを無効状態で起動し、`bench_search` が検索ループの前後で enable / disable を送る（`include/perf_control.h`）。インデックスの読み込みやデータ生成は計測に含まれない
- `perf_event_paranoid=2` のため、ユーザ空間のイベント（`:u`）のみ計測している
- ログ中の `seconds time elapsed` はプログラム全体の時間。検索区間の時間は `task-clock` を見る

## 各プログラム
| ファイル | 内容 |
|---|---|
| `src/build_index.cpp` | データを生成して HNSW インデックスを構築し、`indexes/hnsw.bin` に保存 |
| `src/bench_search.cpp` | 保存済みインデックスを読み込み、検索して Recall / QPS を出力。引数: `[ef]` |
| `src/sample_search.cpp` | hnswlib 公式サンプル（構築と検索が一体になった元のコード。参照用） |
| `include/sample_data.h` | 構築・検索で共通のパラメータと乱数データ生成 |
| `include/perf_control.h` | perf の計測区間を enable / disable する |
| `scripts/perf_search.sh` | `bench_search` を perf stat 付きで実行する |

# マシンスペック
- CPU型番: 12th Gen Intel(R) Core(TM) i5-12500
- ソケット数: 1
- ソケットあたりのコア数: 6
- NUMAノード数: 1
- キャッシュ容量
	-  L1d: 288 KiB (6 インスタンス)
	-  L1i: 192 KiB (6 インスタンス)
	-  L2:  7.5 MiB (6 インスタンス)
	-  L3:  18  MiB (1 インスタンス)
- メモリ容量             
	- Mem: total 62Gi, used 3.1Gi, free 57Gi
	- Swap: total 2.0Gi, used 0B, free 2.0Gi
- OS
	- Ubuntu 24.04.4 LTS
- tool version
	- g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
	- perf version 6.8.12
	- perf paranoid 2
- 対応SIMD命令
	-avx2(avx512は非対応)

## 追加環境情報
- **カーネル:** `6.8.0-110-generic`
- **CPU:** 12th Gen Intel(R) Core(TM) i5-12500
- **メモリ:** total `62Gi` / used `3.3Gi` / free `56Gi` / available `59Gi`（Swap: total `2.0Gi` / used `0B` / free `2.0Gi`）
- **ディスク（`/`）:** `/dev/nvme0n1p2`、容量 `234G` / 使用 `47G`（21%）/ 空き `176G`
- **CPU周波数スケーリング:** `scaling_driver`: `intel_pstate` / `scaling_governor`: `powersave`
- **THP（Transparent Huge Pages）:** `madvise`（`always [madvise] never`）
- **CPU構成:** `Socket(s): 1` / `Core(s) per socket: 6` / `Thread(s) per core: 2` / `CPU(s): 12`（貼り付け表記は `PU(s): 12`。Hyper-Threading 有効）
- **Python パッケージ:** `h5py` 未導入（`ModuleNotFoundError`）。`numpy` のバージョンは未確認
- **補助ツール:** `tmux`（`/usr/bin/tmux`）、`taskset`（`/usr/bin/taskset`）導入済み

## perf 利用可能イベント（計測候補）
- **基本（Hardware event）:** `cycles` (`cpu-cycles`), `instructions`, `cache-references`, `cache-misses`, `branch-instructions` (`branches`), `branch-misses`
- **L1キャッシュ:** `L1-dcache-loads`, `L1-dcache-load-misses`, `L1-dcache-stores`, `L1-icache-load-misses`
- **LLC（L3）:** `LLC-loads`, `LLC-load-misses`, `LLC-stores`, `LLC-store-misses`
- **TLB:** `dTLB-loads`, `dTLB-load-misses`, `dTLB-stores`, `dTLB-store-misses`, `iTLB-load-misses`
- **分岐:** `branch-loads`, `branch-load-misses`
- **備考:** 出力には `cpu_atom/...` と `cpu_core/...` の両方の別名が出ている（実機の `perf stat` でどの指定が有効かは未確認）





