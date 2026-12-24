#pragma once

// perf stat --control fifo:<ctl>,<ack> と連携して、計測区間を enable/disable する。
// 環境変数 PERF_CTL_FIFO / PERF_ACK_FIFO が無ければ何もしない (perf 無しでも実行可能)。
//
//   perf_control::PerfControl perf;
//   perf.enable();   // ここから計測
//   ...
//   perf.disable();  // ここまで

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>

namespace perf_control {

class PerfControl {
public:
    PerfControl() {
        const char* ctl = std::getenv("PERF_CTL_FIFO");
        const char* ack = std::getenv("PERF_ACK_FIFO");
        if (!ctl || !ack) return;
        ctl_fd_ = ::open(ctl, O_WRONLY);
        ack_fd_ = ::open(ack, O_RDONLY);
        if (ctl_fd_ < 0 || ack_fd_ < 0) {
            std::perror("perf_control: open fifo");
            close_fds();
        }
    }
    ~PerfControl() { close_fds(); }
    PerfControl(const PerfControl&) = delete;
    PerfControl& operator=(const PerfControl&) = delete;

    bool active() const { return ctl_fd_ >= 0; }
    void enable() { send("enable\n"); }
    void disable() { send("disable\n"); }

private:
    // コマンドを送り、perf から "ack\n" が返るまで待つ (ack 後に計測状態が切り替わっている)
    void send(const char* cmd) {
        if (!active()) return;
        if (::write(ctl_fd_, cmd, std::strlen(cmd)) < 0) {
            std::perror("perf_control: write");
            return;
        }
        char buf[16];
        if (::read(ack_fd_, buf, sizeof(buf)) <= 0) {
            std::perror("perf_control: read ack");
        }
    }
    void close_fds() {
        if (ctl_fd_ >= 0) ::close(ctl_fd_);
        if (ack_fd_ >= 0) ::close(ack_fd_);
        ctl_fd_ = ack_fd_ = -1;
    }

    int ctl_fd_ = -1;
    int ack_fd_ = -1;
};

}  // namespace perf_control
