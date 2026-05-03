# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Sistemas Operativos
# Curso: 2º
# Práctica 1: Programación de aplicaciones - Parte I, II, III
# Autor: Lucciano Sileo
# Correo: alu0101501253@ull.edu.es
# Fecha: 13/09/2023
# 
# Archivo: Makefile (programa compilación)
# 
# Referencias:
# Enlaces de interés: 
# Historial de revisiones
# 12/09/2023 - Creación (primera versión) del código


###############
#  VARIABLES	#
###############
# Nombre del proyecto
NAMEPRAC 	= 	NETCP_3
NAMEEXEC	=		netcp_2

SHELL			=		/bin/sh
# Variable de posición del directorio src
SRCDIR 		= 	src
BINDIR 		= 	bin
OBJDIR 		= 	$(SRCDIR)/obj

# Elección de compilador
CXX 			= 	g++
# -g para depurar. -Wall para avisos
CXXFLAGS 	= 	-std=c++2b -Wall
O					=		-o

MD 				= 	mkdir -p
RM 				= 	rm -rf

SRC =	$(patsubst $(SRCDIR)/%.cc, $(OBJDIR)/%.o,\
			$(wildcard $(SRCDIR)/*.cc))

all: $(NAMEPRAC)

$(NAMEPRAC): $(SRC)
	@$(MD) $(BINDIR) 
	@echo $(SRC)
	@$(CXX) $(CXXFLAGS) $(SRC) $O $(BINDIR)/$(NAMEEXEC)
	@echo "Ejecutable completado!" 
  
$(OBJDIR)/%.o: $(SRCDIR)/%.cc 
	@$(MD) $(OBJDIR) 
	@echo $< $@ 
	@$(CXX) $(CXXFLAGS) -g -c $< $O $@ 

clean:
	@echo "Eliminando carpetas OBJ y BIN"
	$(RM) $(OBJDIR)
	$(RM) $(BINDIR)
	@rm testfile_*
	@echo rm tesfile
	@echo "Eliminación completada"

init:
	@echo "Creando directorios bases y archivos (src, main, tools...)"
	
	$(MD) ./src
	
	@cd ./$(SRCDIR); echo $(CABECERA) > "$(NAMEEXEC).cc"
	@cd ./$(SRCDIR); echo $(CABECERA) > "tools.cc"
	@cd ./$(SRCDIR); echo $(CABECERA) > "tools.h"

	@touch ./$(NAMEPRAC)/README.md
	@cp Makefile ./$(NAMEPRAC)

	@echo "\nFinalizada la creación de archivos"

testfile:
	@dd if=/dev/urandom of=testfile_500k bs=500K count=1 iflag=fullblock
	@echo "Creando testefile_500k"
	@dd if=/dev/urandom of=testfile_100k bs=100k count=1 iflag=fullblock
	@echo "Creando testefile_100k"


clean_all:
	@echo "Eliminando todos los archivos de $(NAMEPRAC)"
	rm -rf $(NAMEPRAC)
	@echo "Eliminación completada"


CABECERA	= "/**\n\
 * @file $(NAMEEXEC).cc\n\
 * @author Lucciano Sileo (alu0101501253)\n\
 * @brief\n\
 * @version 0.1\n\
 * @date 02/12/23\n\
 * \n\
 * @copyright Copyright (c) 2023\n\
 */\n"
