CFLAGS += -W -Wall -Wextra -Werror -Wformat-security -Wformat -O2 -fPIE 
CFLAGS += -fstack-protector-all -fstack-clash-protection -D_FORTIFY_SOURCE=2

LDFLAGS += -pie -Wl,-z,relro,-z,now -s

color:

install: color install_manpages install_autocomplete
	sudo cp color /usr/local/bin/

install_autocomplete:
	sudo mkdir -p /usr/local/share/bash-completion/completions
	sudo cp	color_autocomplete /usr/local/share/bash-completion/completions/color

uninstall_autocomplete:
	sudo rm /usr/local/share/bash-completion/completions/color

install_manpages:
	sudo mkdir -p /usr/local/share/man/man1
	sudo mkdir -p /usr/local/share/man/de/man1/
	sudo cp color_en.1 /usr/local/share/man/man1/color.1
	sudo cp color_de.1 /usr/local/share/man/de/man1/color.1
	sudo gzip /usr/local/share/man/man1/color.1
	sudo gzip /usr/local/share/man/de/man1/color.1
	sudo mandb

uninstall_manpages: 
	sudo rm -f /usr/local/share/man/man1/color.1.gz
	sudo rm -f /usr/local/share/man/de/man1/color.1.gz
	sudo rm -f /usr/local/share/bash-completion/completions/color
	sudo mandb

uninstall: uninstall_manpages uninstall_autocomplete
	sudo rm -f /usr/local/bin/color



clean:
	$(RM) color *~
