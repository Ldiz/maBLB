##########################################################################
##									##
##    The present Makefile is a pure configuration file, in which 	##
##    you can select compilation options. Compilation dependencies	##
##    are managed automatically through the Python library SConstruct.  ##
##   	 								##	
##########################################################################

# USE: multiple arguments are separated by spaces.
# For example: projectFiles = file1.cpp file2.cpp
#              optimFlags   = -O -finline-functions

# Name of source files in current directory 
# to compile and link with maBLB
projectFiles = main.cpp
# Leading directory of the maBLB source code
maBLBRoot    = ../..
# Set optimization flags on/off (true/false)
optimize     = false
# Set debug mode and debug flags on/off
debug        = false
# Set profiling flags on/off
profile      = false
# Set MPI-parallel mode on/off
parallel     = false
# Compiler to use without MPI parallelism
serialCXX    = g++
# Compiler to use with MPI parallelism
parallelCXX  = mpicxx
# Compiler flags to use when optimization mode is on
optimFlags   = -O3
# General linker flags
linkFlags    =
# General compiler flags
compileFlags = -std=c++0x #-Wall
# Compiler flags to use when debug mode is on
debugFlags   = -g
# Compiler flags to use when profile mode is on
profileFlags = -pg

##########################################################################
##									##
##   All code below this line is just about forwarding the options	##
##   to SConstruct. It is recommended not to modify anything there. 	##
##									##
##########################################################################

SCons = /usr/bin/scons -f $(maBLBRoot)/SConstruct

SConsArgs = maBLBRoot=$(maBLBRoot) 		\
            projectFiles="$(projectFiles)" 	\
            optimize=$(optimize) 		\
            debug=$(debug) 			\
            profile=$(profile) 			\
            parallel=$(parallel)		\
            serialCXX=$(serialCXX) 		\
            parallelCXX=$(parallelCXX) 		\
            compileFlags="$(compileFlags)" 	\
            linkFlags="$(linkFlags)" 		\
            optimFlags="$(optimFlags)" 		\
            debugFlags="$(debugFlags)" 		\
	    profileFlags="$(profileFlags)"

compile: 
	$(SCons) $(SConsArgs)

clean: 
	$(SCons) -c $(SConsArgs)

