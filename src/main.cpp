#include "config.hpp"
#include <csignal>
#include <cstdio>
#include <span>
#include <sys/wait.h>

constexpr int TIMEOUT = 30;
static sigset_t set;

static void spawn(std::span<const char *const> argv) {
  switch (fork()) {
  case 0:
    sigprocmask(SIG_UNBLOCK, &set, nullptr);
    setsid();
    execvp(argv[0], const_cast<char *const *>(argv.data()));
    perror("execvp");
    _exit(1);
  case -1:
    perror("fork");
  }
}

static void sigpoweroff() { spawn(rcpoweroffcmd); }
static void sigreboot() { spawn(rcrebootcmd); }
static void sigreap() {
  while (waitpid(-1, nullptr, WNOHANG) > 0) {
    continue;
  }
  alarm(TIMEOUT);
}

static struct {
  int sig;
  void (*handler)();
} sigmap[]{
    {SIGUSR1, sigpoweroff},
    {SIGCHLD, sigreap},
    {SIGALRM, sigreap},
    {SIGINT, sigreboot},
};

int main(void) {
  if (getpid() != 1) {
    return 1;
  }

  chdir("/");
  sigfillset(&set);
  sigprocmask(SIG_BLOCK, &set, nullptr);
  spawn(rcinitcmd);

  int sig;
  while (true) {
    alarm(TIMEOUT);
    sigwait(&set, &sig);

    for (auto s : sigmap) {
      if (s.sig == sig) {
        s.handler();
        break;
      }
    }
  }

  // not reachable
  return 0;
}
