#
# Sconstruct -- Scons configuration file.
#

import os
import sys
import glob

argdict = dict(ARGLIST)
### Read input parameters
maBLBRoot     = argdict['maBLBRoot']
projectFiles  = Split(argdict['projectFiles'])
optimize      = argdict['optimize'].lower() == 'true'
debug         = argdict['debug'].lower() == 'true'
profile       = argdict['profile'].lower() == 'true'
parallel      = argdict['parallel'].lower() == 'true'
serialCXX     = argdict['serialCXX']
parallelCXX   = argdict['parallelCXX']
compileFlags  = Split(argdict['compileFlags'])
linkFlags     = Split(argdict['linkFlags'])
optimFlags    = Split(argdict['optimFlags'])
debugFlags    = Split(argdict['debugFlags'])
profileFlags  = Split(argdict['profileFlags'])

flags         = compileFlags
allPaths      = [maBLBRoot+'/include'] + \
                [maBLBRoot+'/tools/geomforge/include'] + \
                [maBLBRoot+'/tools/vsforge/include']

if optimize:
    flags.append(optimFlags)
    
if debug:
    flags.append(debugFlags)
    flags.append('-DDEBUG')

if profile:
    flags.append(profileFlags)
    linkFlags.append(profileFlags)

if parallel:
    compiler = parallelCXX
    flags.append('-DPARALLEL')
else:
    compiler = serialCXX

env = Environment ( ENV       = os.environ,
                    CXX       = compiler,
                    CXXFLAGS  = flags,
                    LINKFLAGS = linkFlags,
                    CPPPATH   = allPaths )

env.Program(projectFiles)

### End of File
