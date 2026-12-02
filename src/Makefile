
VPATH  = .
CC     = gcc
WINDRES = windres.exe
CFLAGS = -Wall -O2

%.o: %.c $(CC) $(CFLAGS) -c $< -o $@ 

OBJ =	bytes.o hmac.o totp.o sha1.o str.o WinTOTiPBackground.o WinTOTiP.o WinTOTiP.res

LIBS = -mwindows -lwinmm -ldinput -lstdc++ -liphlpapi -lm


WinTOTiP.exe: $(OBJ)
	  $(CC) $(OBJ) -o "WinTOTiP.exe" $(LIBS)


clean:
	rm -f WinTOTiP

WinTOTiP.res: WinTOTiP.rc
	$(WINDRES) -i WinTOTiP.rc --input-format=rc -o WinTOTiP.res -O coff -v
