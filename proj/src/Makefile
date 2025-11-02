# name of the program (Minix service)
PROG=proj

.PATH: ${.CURDIR}/model/
.PATH: ${.CURDIR}/controller/
.PATH: ${.CURDIR}/controller/video/
.PATH: ${.CURDIR}/controller/keyboard/
.PATH: ${.CURDIR}/controller/timer/
.PATH: ${.CURDIR}/view/
.PATH: ${.CURDIR}/model/

# source code files to be compiled
SRCS = main.c game.c utils.c gpu.c view.c keyboard.c timer.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic

# list of library dependencies
DPADD += ${LIBLCF}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk> 
