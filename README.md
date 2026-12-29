# synit
_a **Sy**stem I**nit**iator_
A rewrite from [sinit](https://core.suckless.org/sinit/).  

## Why
synit comes with an ambition to modernize sinit,
it includes translating from original C99 codebase into more modern approach like C++23.

## How
There are 3 signals that synit will act on.
- `SIGUSR1`: powers off the machine.
- `SIGINT`:  reboots the machine (or alternatively via ctrl-alt-del).
- `SIGCHLD`: reap children
For more information, see `sigmap[]` array.

## Building
This command installs sinit binary into /usr/local/sbin/sinit.  
```bash
make install
```

## Usage
First of all, set init parameter to /usr/local/sbin/sinit in boot configuration.  
```
init=/usr/local/sbin/sinit
```

Example boot script located in `scripts/` folder, it tested and worked on Artix Linux (kernel v7.3.9-artix1-1).
Take a note that only boot process works here, somehow reboot and shutdown stucks here (deinit.rc issue).  
If you really want to use it, move the `scripts/` folder to `/etc/synit` or somewhere in your config file.  
```bash
sudo cp -r ./scripts /etc/synit
```

Config file of synit is a C++ header file (same like traditional sinit).  
Yeah, it requires you to recompile synit everytime you change the config.  
The default values are:
- rcinitcmd = { "/etc/synit/init.rc" }
- rcrebootcmd = {"/etc/synit/deinit.rc", "reboot" }
- rcpoweroffcmd = { "/etc/synit/deinit.rc", "poweroff" }

## What's next?
There's a desire in me to develop more, such as:
- Make configuration script, so recompile is no longer required.

## Credits
- [Dimitris Papastamos](mailto:sin@2f30.org) for writing original sinit
- [Rich Felker](https://github.com/richfelker) for being an inspiration behind sinit (See also: [Rich Felker's minimal init](https://gist.github.com/rofl0r/6168719))
- [Void Linux](https://github.com/void-linux) for providing init and shutdown script (See also: [Void runit scripts](https://github.com/void-linux/void-runit))
- [Morpheus linux distro](http://git.2f30.org/morpheus/)
