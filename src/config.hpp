#include <array>

static constexpr std::array<const char *, 2> rcinitcmd{"/etc/synit/init.rc",
                                                       nullptr};
static constexpr std::array<const char *, 3> rcrebootcmd{"/etc/synit/deinit.rc",
                                                         "reboot", nullptr};
static constexpr std::array<const char *, 3> rcpoweroffcmd{
    "/etc/synit/deinit.rc", "poweroff", nullptr};
