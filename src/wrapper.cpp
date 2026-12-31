#include "wrapper.hpp"

namespace wrapper {

[[nodiscard]]
std::expected<pid_t, ForkError> fork() noexcept {
  pid_t pid{::fork()};
  if (pid == -1) {
    return std::unexpected(ForkError{});
  }
  return pid;
}

}  // namespace wrapper
