# Chemins du projet
SRC_DIR   = ..\SRC
BUILD_DIR = ..\BUILD
OBJ_DIR   = ..\OBJ
EXE 	  = DOSCUBE.EXE

# Chemins Borland C++ 3.1
BC_PATH  = C:\BORLANDC
INCLUDES = -I$(BC_PATH)\INCLUDE -I$(SRC_DIR)
LIBS     = -L$(BC_PATH)\LIB
BGI      = $(BC_PATH)\BGI
CC       = bcc

# Indique à Borland Make où chercher les fichiers sources .cpp
.path.cpp = $(SRC_DIR)
.autodepend

# Par défaut, si DEBUG n'est pas défini, on est en Release
!ifdef DEBUG
CFLAGS = -mm -v -y -O- -N $(INCLUDES)   # Debug info, pas d'optimisation, test de pile
!else
CFLAGS = -mm -v- -O2 -G -vi -2 -d -y- $(INCLUDES)   # Medium, vitesse, code 286
!endif

TARGET = $(BUILD_DIR)\$(EXE)

# Fichiers objets générés dans le dossier build
BUILD_OBJS = $(OBJ_DIR)\main.obj \
			 $(OBJ_DIR)\cube.obj \
 			 $(OBJ_DIR)\renderer.obj \
			 $(OBJ_DIR)\mouse.obj \
			 $(OBJ_DIR)\control.obj \
			 $(OBJ_DIR)\lang.obj \
			 $(OBJ_DIR)\timer.obj \
			 $(OBJ_DIR)\history.obj \
			 $(OBJ_DIR)\options.obj \
			 $(OBJ_DIR)\cpu.obj \
			 $(OBJ_DIR)\about.obj \
			 $(OBJ_DIR)\video.obj \
			 $(OBJ_DIR)\egagfx.obj

# 1. RÈGLE DE LIAISON FINALE
$(TARGET): $(BUILD_OBJS)
	$(CC) $(CFLAGS) $(LIBS) -e$(TARGET) @&&|
$(BUILD_OBJS)
|


# 2. RÈGLE GÉNÉRIQUE DE COMPILATION (.cpp -> .obj dans OBJ_DIR)
.cpp.obj:
	$(CC) $(CFLAGS) -n$(OBJ_DIR) -c $<

# Nettoyage complet
clean:
	del $(OBJ_DIR)\*.obj
	del $(TARGET)
	del $(BUILD_DIR)\log.txt