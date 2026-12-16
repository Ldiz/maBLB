/// \file   globals.hpp
/// \author Léonard Izarra <leonardizarra@gmail.com>
/// \date   Tue Jun 22 18:46:49 2010
/// \brief  Global definitions
 
#ifndef _GLOBALS_H_
#define _GLOBALS_H_

//#include <boost/multi_array.hpp>
#include <array>

#include <fstream>
#include <iostream>
#include <sstream>

#include <cmath>
#include <limits>

#include <stdlib.h>

#ifdef PARALLEL
#else
#endif // PARALLEL

enum node_type {Solid = 0, Fluid = 1, Bound = 2};

typedef long double Tfloat;
typedef int Tint;
typedef size_t Tuint;

#ifdef DEBUG
// Assertions
#include <cassert>
#define ASSERT( CONDITION )  assert( CONDITION );

// Exception handling
#define THROW( MESSAGE )                                                \
  {                                                                     \
    std::cout << "Error: "   << MESSAGE                                 \
              << " in file " << __FILE__                                \
              << " at line " << __LINE__                                \
              << std::endl;                                             \
    exit(1);                                                            \
  }

#else
  #define ASSERT( CONDITION )
  #define THROW( MESSAGE )
#endif // DEBUG

 


#define PRECISION std::numeric_limits<double>::digits10

// Macros
template<class T>
inline T SQR(const T a)
{
  return a*a;
}

template<class T>
inline const T &MAX(const T &a, const T &b)
{
  return b > a ? (b) : (a);
}

template<class T>
inline const T &MIN(const T &a, const T &b)
{
  return b < a ? (b) : (a);
}

template<class T>
inline T SIGN(const T a)
{
  if (!a)
    return 0;
  else
    return a < 0  ? (-1) : (1);
}

template<class T>
inline T ODD(const T a)
{
  return a%2 ? (1) : (0);
}

template<class T>
inline T EVEN(const T a)
{
  return a%2 ? (0) : (1);
}

template<class T>
inline void SWAP(T &a, T &b)
{
  T swap = a;
  a = b;
  b = swap;
}


#endif /* _GLOBALS_H_ */

