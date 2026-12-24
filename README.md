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





