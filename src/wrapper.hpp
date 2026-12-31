/**
 * Wraps traditional POSIX C API into idiomatic C++ code.
 */

#include <sys/wait.h>

#include <expected>

namespace wrapper {

struct ForkError {};

[[nodiscard]]
std::expected<pid_t, ForkError> fork() noexcept;

}  // namespace wrapper
