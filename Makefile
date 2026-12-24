CXX      ?= g++
CXXFLAGS ?= -O3 -march=native -std=c++17

HNSWLIB_DIR = third-party/hnswlib
HNSWLIB_HDR = $(HNSWLIB_DIR)/hnswlib/hnswlib.h
HEADERS     = include/sample_data.h include/perf_control.h

BINS = build/build_index build/bench_search
EF  ?= 10

.PHONY: all setup index search perf clean

# ビルド (変更があったものだけ)
all: $(BINS)

build/%: src/%.cpp $(HEADERS) $(HNSWLIB_HDR) | build
	$(CXX) $(CXXFLAGS) $< -o $@

build indexes results:
	mkdir -p $@

# hnswlib が無いときは案内を出して止める
$(HNSWLIB_HDR):
	@echo "error: $(HNSWLIB_HDR) が見つかりません。先に 'make setup' を実行してください。" >&2
	@exit 1

# 初回セットアップ: hnswlib の clone と出力用ディレクトリの作成
setup: | build indexes results
	@if [ -f $(HNSWLIB_HDR) ]; then \
		echo "hnswlib は取得済み: $(HNSWLIB_DIR)"; \
	else \
		git clone https://github.com/nmslib/hnswlib $(HNSWLIB_DIR); \
	fi

# インデックス作成 -> indexes/hnsw.bin
index: build/build_index | indexes
	./build/build_index

# 検索 (recall / QPS)。例: make search EF=50
search: build/bench_search
	./build/bench_search $(EF)

# 検索ループだけを perf stat で計測。例: make perf EF=50
perf: build/bench_search | results
	scripts/perf_search.sh $(EF)

clean:
	rm -f $(BINS)
