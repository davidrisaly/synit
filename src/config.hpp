#include <array>

namespace config {

static constexpr std::array initcmd{
    "/etc/synit/init.rc",
    static_cast<const char*>(nullptr),
};
static constexpr std::array rebootcmd{
    "/etc/synit/deinit.rc",
    "reboot",
    static_cast<const char*>(nullptr),
};
static constexpr std::array poweroffcmd{
    "/etc/synit/deinit.rc",
    "poweroff",
    static_cast<const char*>(nullptr),
};

}  // namespace config
