#include <sys/wait.h>
#include <unistd.h>

#include <cstdio>
#include <expected>
#include <span>
#include <variant>

#include "config.hpp"
#include "wrapper.hpp"

struct ExecError {};
using SpawnError = std::variant<wrapper::ForkError, ExecError>;

static void sigpoweroff();
static void sigreboot();
static void sigreap();
static void spawn(std::span<const char* const> argv);

static sigset_t set;
constexpr int TIMEOUT = 30;
using SignalHandler = void();
struct SignalEntry {
  int sig;
  SignalHandler* handler;
};

static std::array sigmap{
    SignalEntry{SIGUSR1, sigpoweroff},
    SignalEntry{SIGCHLD, sigreap},
    SignalEntry{SIGALRM, sigreap},
    SignalEntry{SIGINT, sigreboot},
};

static void sigpoweroff() { spawn(config::poweroffcmd); }
static void sigreboot() { spawn(config::rebootcmd); }
static void sigreap() {
  while (waitpid(-1, nullptr, WNOHANG) > 0);
  alarm(TIMEOUT);
}

static void spawn(std::span<const char* const> argv) {
  auto res = wrapper::fork();
  if (!res) {
    std::perror("fork");
  }

  if (*res == 0) {
    sigprocmask(SIG_UNBLOCK, &set, nullptr);
    setsid();
    execvp(argv[0], const_cast<char* const*>(argv.data()));
    std::perror("execvp");
    _exit(1);
  }
}

int main(void) {
  if (getpid() != 1) {
    return 1;
  }

  chdir("/");
  sigfillset(&set);
  sigprocmask(SIG_BLOCK, &set, nullptr);
  spawn(config::initcmd);

  int sig;
  while (true) {
    alarm(TIMEOUT);
    sigwait(&set, &sig);

    for (auto& s : sigmap) {
      if (s.sig == sig) {
        s.handler();
        break;
      }
    }
  }
}
