EXE=final
# Object files for scene objects — grouped by category
SCENE_OBJS = objects/terrain.o objects/constructions.o objects/vehicles.o objects/traffic.o collision.c
all: $(EXE)
#  Msys/MinGW
ifeq "$(OS)" "Windows_NT"
CFLG=-O3 -Wall -DUSEGLEW
LIBS=-lfreeglut -lglew32 -lglu32 -lopengl32 -lm
CLEAN=rm -f *.exe *.o *.a objects/*.o
else
#  OSX
ifeq "$(shell uname)" "Darwin"
CFLG=-O3 -Wall -Wno-deprecated-declarations
LIBS=-framework GLUT -framework OpenGL
#  Linux/Unix/Solaris
else
CFLG=-O3 -Wall
LIBS=-lglut -lGLU -lGL -lm
endif
CLEAN=rm -f $(EXE) *.o *.a objects/*.o
endif
# Dependencies — utility sources
final.o: final.c objects.h CSCIx229.h
fatal.o: fatal.c CSCIx229.h
errcheck.o: errcheck.c CSCIx229.h
print.o: print.c CSCIx229.h
loadtexbmp.o: loadtexbmp.c CSCIx229.h
loadobj.o: loadobj.c CSCIx229.h
# Dependencies — scene object sources
objects/terrain.o:       objects/terrain.c       objects.h CSCIx229.h
objects/constructions.o: objects/constructions.c objects.h CSCIx229.h
objects/vehicles.o:      objects/vehicles.c      objects.h CSCIx229.h
objects/traffic.o:       objects/traffic.c       objects.h CSCIx229.h
# Create utility archive
CSCIx229.a: fatal.o errcheck.o print.o loadtexbmp.o loadobj.o
	ar -rcs $@ $^
# Compile rules
.c.o:
	gcc -c $(CFLG) -I. $< -o $@
objects/%.o: objects/%.c
	gcc -c $(CFLG) -I. $< -o $@
# Link
final: final.o $(SCENE_OBJS) CSCIx229.a
	gcc $(CFLG) -o $@ $^ $(LIBS)
clean:
	$(CLEAN)


