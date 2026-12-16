/**
 * @file   array.hpp
 * @author Léonard Izarra <leonardizarra@gmail.com>
 * @date   Thu Dec 17 11:57:55 2009
 * 
 * @brief  General purpose arrays.
 * 
 * 
 */
#ifndef ARRAY_HPP
#define ARRAY_HPP

#include "globals.hpp"
#include <iostream>

/**
 * @class Array1D
 * @brief 1-Dimentional array
 */
template <class T>
class Array1D
{
public:
  Array1D();
  ~Array1D();
  Array1D(Tint n);	        // Zero-based array
  Array1D(Tint n, const T &a);	// Initialize to constant
  Array1D(const Array1D &rhs);	// Copy constructor
  Array1D & operator=(const Array1D &rhs);
  Array1D   operator+(const Array1D &rhs);
  Array1D   operator-(const Array1D &rhs);
  Array1D   operator*(const T &a);
  inline T & operator[](const Tint i);
  inline const T & operator[](const Tint i) const;
  inline Tint size() const;
  void resize(Tint newn);     
  void assign(Tint newn, const T &a); // Resize and assign

private:
  Tint nn;
  T *v;
};

typedef Array1D<Tfloat> Array1D_float;
typedef Array1D<Tint>   Array1D_int;

/**
 * @class Array2D
 * @brief 2-Dimentional array
 */
template <class T>
class Array2D
{
public:
  Array2D();
  ~Array2D();
  Array2D(Tint n, Tint m);	         // Zero-based array
  Array2D(Tint n, Tint m, const T &a);   // Initialize to constant
  Array2D(const Array2D &rhs);	         // Copy constructor
  Array2D & operator=(const Array2D &rhs);
  Array2D   operator+(const Array2D &rhs);
  Array2D   operator-(const Array2D &rhs);
  Array2D   operator*(const T &a);
  inline T* operator[](const Tint i);
  inline const T* operator[](const Tint i) const;
  inline Tint size(const Tint dir) const;
  void resize(Tint newn, Tint newm);
  void assign(Tint newn, Tint newm, const T &a); // Resize and assign

private:
  Tint nn;
  Tint mm;
  T **v;
};

typedef Array2D<Tfloat> Array2D_float;
typedef Array2D<Tint>   Array2D_int ;

/**
 * @class Array3D
 * @brief 3-Dimentional array
 */
template <class T>
class Array3D
{
public:
  Array3D();
  ~Array3D();
  Array3D(Tint n, Tint m, Tint k);              // Zero-based array
  Array3D(Tint n, Tint m, Tint k, const T &a);  // Initialize to constant
  Array3D(const Array3D &rhs);	                // Copy constructor
  Array3D & operator=(const Array3D &rhs);
  Array3D   operator+(const Array3D &rhs);
  Array3D   operator-(const Array3D &rhs);
  Array3D   operator*(const T &a);
  inline T** operator[](const Tint i);
  inline const T* const * operator[](const Tint i) const;
  inline Tint size(const Tint dir) const;
  void resize(Tint newn, Tint newm, Tint newk);
  void assign(Tint newn, Tint newm, Tint newk, const T &a);

private:
  Tint nn;
  Tint mm;
  Tint kk;
  T ***v;
};

typedef Array3D<Tfloat> Array3D_float;
typedef Array3D<Tint>   Array3D_int;

/* 1-D Array *******************************************/
/*******************************************************/
template <class T>
Array1D<T>::Array1D()
  : nn(0), v(NULL)
{ }

template <class T>
Array1D<T>::~Array1D()
{
  if (v != NULL)
    delete[] (v);
}

template <class T>
Array1D<T>::Array1D(Tint n)
  : nn(n), v(n>0 ? new T[n] : NULL)
{ }

template <class T>
Array1D<T>::Array1D(Tint n, const T& a)
  : nn(n), v(n>0 ? new T[n] : NULL)
{
  for(Tint i = 0; i < n; i++)
    v[i] = a;
}

template <class T>
Array1D<T>::Array1D(const Array1D<T> &rhs)
  : nn(rhs.nn), v(nn>0 ? new T[nn] : NULL)
{
  for(Tint i = 0; i < nn; i++)
    v[i] = rhs[i];
}

template <class T>
Array1D<T> & Array1D<T>::operator=(const Array1D<T> &rhs)
{
  if (this != &rhs)
    {
      if (nn != rhs.nn)
        {
          if (v != NULL)
            delete [] (v);
          
          nn = rhs.nn;
          v = nn>0 ? new T[nn] : NULL;
        }
      for (Tint i = 0; i < nn; i++)
        v[i] = rhs[i];
    }
  return *this;
}

template <class T>
Array1D<T> Array1D<T>::operator+(const Array1D<T> &rhs)
{
  if (rhs.nn!=this->nn)
    {
      THROW("Array1D, inconsistant operation.");
    }
  Array1D<T> res(this->nn);
  for (Tint i = 0; i<this->nn; ++i)
    res.v[i] = this->v[i] + rhs.v[i];
  
  return res;
}

template <class T>
Array1D<T> Array1D<T>::operator-(const Array1D<T> &rhs)
{
  if (rhs.nn!=this->nn)
    {
      THROW("Array1D, inconsistant operation.");
    }
  Array1D<T> res(this->nn);
  for (Tint i = 0; i<this->nn; ++i)
    res.v[i] = this->v[i] - rhs.v[i];
  
  return res;
}

template <class T>
Array1D<T> Array1D<T>::operator*(const T &a)
{
  Array1D<T> res(this->nn);
  for (Tint i = 0; i<this->nn; ++i)
    res.v[i] = this->v[i]*a;
  
  return res;
}

template <class T>
inline T & Array1D<T>::operator[](const Tint i)
{
  return v[i];
}

template <class T>
inline const T & Array1D<T>::operator[](const Tint i) const
{
  return v[i];
}

template <class T>
inline Tint Array1D<T>::size() const
{
  return nn;
}

template <class T>
void Array1D<T>::resize(Tint newn)
{
  if (newn != nn)
    {
      if (v != NULL)
        delete[] (v);

      nn = newn;
      v = nn > 0 ? new T[nn] : NULL;
    }
}

template <class T>
void Array1D<T>::assign(Tint newn, const T& a)
{
  if (newn != nn)
    {
      if (v != NULL)
        delete[] (v);
      
      nn = newn;
      v = nn > 0 ? new T[nn] : NULL;
    }
  
  for (Tint i = 0; i < nn; i++)
    v[i] = a;
}

/* 2-D Array *******************************************/
/*******************************************************/
template <class T>
Array2D<T>::Array2D()
  : nn(0), mm(0), v(NULL)
{ }

template <class T>
Array2D<T>::~Array2D()
{
  if (v != NULL)
    {
      delete[] (v[0]);
      delete[] (v);
    }
}

template <class T>
Array2D<T>::Array2D(Tint n, Tint m)
  : nn(n), mm(m), v(n>0 ? new T*[n] : NULL)
{
  Tint nel = m*n;

  if (v)
    v[0] = nel>0 ? new T[nel] : NULL;

  for (Tint i = 1; i < n; i++)
    v[i] = v[i-1] + m;
}

template <class T>
Array2D<T>::Array2D(Tint n, Tint m, const T &a)
  : nn(n), mm(m), v(n>0 ? new T*[n] : NULL)
{
  Tint nel = m*n;

  if (v)
    v[0] = nel>0 ? new T[nel] : NULL;

  for (Tint i = 1; i < n; i++)
    v[i] = v[i-1] + m;
  
  for (Tint i = 0; i < n; i++)
    for (Tint j = 0; j < m; j++)
      v[i][j] = a;
}

template <class T>
Array2D<T>::Array2D(const Array2D &rhs)
  : nn(rhs.nn), mm(rhs.mm), v(nn>0 ? new T*[nn] : NULL)
{
  Tint nel = mm*nn;
  
  if (v)
    v[0] = nel>0 ? new T[nel] : NULL;

  for (Tint i = 1; i < nn; i++)
    v[i] = v[i-1] + mm;
  
  for (Tint i = 0; i < nn; i++)
    for (Tint j = 0; j < mm; j++)
      v[i][j] = rhs[i][j];
}

template <class T>
Array2D<T> & Array2D<T>::operator=(const Array2D<T> &rhs)
{
  if (this != &rhs)
    {
      if (nn!=rhs.nn || mm!=rhs.mm)
        {
          if (v != NULL)
            {
              delete[] (v[0]);
              delete[] (v);
            }
          
          nn=rhs.nn;
          mm=rhs.mm;
          v = nn>0 ? new T*[nn] : NULL;
          
          Tint nel= mm*nn;
          if (v)
            v[0] = nel>0 ? new T[nel] : NULL;
          
          for (Tint i = 1; i < nn; i++)
            v[i] = v[i-1] + mm;
        }
      
      for (Tint i = 0; i < nn; i++)
        for (Tint j = 0; j < mm; j++)
          v[i][j] = rhs[i][j];
    }
  
  return *this;
}

template <class T>
Array2D<T> Array2D<T>::operator+(const Array2D<T> &rhs)
{
#ifdef DEBUG
  if (rhs.nn!=this->nn || rhs.mm!=this->mm )
    {
      THROW("Array2D, inconsistant operation.");
    }
#endif
  
  Array2D<T> res(this->nn, this->mm);
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      res.v[i][j] = this->v[i][j] + rhs.v[i][j];
  
  return res;
}

template <class T>
Array2D<T> Array2D<T>::operator-(const Array2D<T> &rhs)
{
#ifdef DEBUG
  if (rhs.nn!=this->nn || rhs.mm!=this->mm )
    {
      THROW("Array2D, inconsistant operation.");
    }
#endif
  
  Array2D<T> res(this->nn, this->mm);
  
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      res.v[i][j] = this->v[i][j] - rhs.v[i][j];
  
  return res;
}

template <class T>
Array2D<T> Array2D<T>::operator*(const T &a)
{
  Array2D<T> res(this->nn, this->mm);
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      res.v[i][j] = this->v[i][j]*a;
  
  return res;
}

template <class T>
inline T* Array2D<T>::operator[](const Tint i)
{
  return v[i];
}

template <class T>
inline const T* Array2D<T>::operator[](const Tint i) const
{
  return v[i];
}

template <class T>
inline Tint Array2D<T>::size(const Tint dir) const
{
  switch(dir)
    {
    case 0 : 
      return nn;
      break;
    case 1 :
      return mm;
    }
  return 0;
}

template <class T>
void Array2D<T>::resize(Tint newn, Tint newm)
{
  if (newn!=nn || newm!=mm)
    {
      if (v != NULL)
        {
          delete[] (v[0]);
          delete[] (v);
        }
      
      nn = newn;
      mm = newm;
      v = nn>0 ? new T*[nn] : NULL;
      
      Tint nel = mm*nn;
      if (v)
        v[0] = nel>0 ? new T[nel] : NULL;
      
      for (Tint i = 1; i < nn; i++)
        v[i] = v[i-1] + mm;
    }
}

template <class T>
void Array2D<T>::assign(Tint newn, Tint newm, const T& a)
{
  if (newn!=nn || newm!=mm)
    {
      if (v != NULL)
        {
          delete[] (v[0]);
          delete[] (v);
        }
      
    nn = newn;
    mm = newm;
    v = nn>0 ? new T*[nn] : NULL;
    
    Tint nel = mm*nn;
    if (v)
      v[0] = nel>0 ? new T[nel] : NULL;
    
    for (Tint i = 1; i < nn; i++)
      v[i] = v[i-1] + mm;
    }
  
  for (Tint i = 0; i < nn; i++)
    for (Tint j = 0; j < mm; j++)
      v[i][j] = a;
}

/* 3-D Array *******************************************/
/*******************************************************/
template <class T>
Array3D<T>::Array3D()
  : nn(0), mm(0), kk(0), v(NULL)
{ }

template <class T>
Array3D<T>::~Array3D()
{
  if (v != NULL)
    {
      delete[] (v[0][0]);
      delete[] (v[0]);
      delete[] (v);
    }
}

template <class T>
Array3D<T>::Array3D(Tint n, Tint m, Tint k)
  : nn(n), mm(m), kk(k), v(new T**[n])
{
  v[0] = new T*[n*m];
  v[0][0] = new T[n*m*k];

  for(Tint j = 1; j < m; j++)
    v[0][j] = v[0][j-1] + k;

  for(Tint i = 1; i < n; i++)
    {
      v[i] = v[i-1] + m;
      v[i][0] = v[i-1][0] + m*k;
      
      for(Tint j = 1; j < m; j++)
        v[i][j] = v[i][j-1] + k;
    }
}

template <class T>
Array3D<T>::Array3D(Tint n, Tint m, Tint k, const T &a)
  : nn(n), mm(m), kk(k), v(new T**[n])
{
  v[0] = new T*[n*m];
  v[0][0] = new T[n*m*k];
  
  for(Tint j = 1; j < m; j++)
    v[0][j] = v[0][j-1] + k;
  
  for(Tint i = 1; i < n; i++)
    {
      v[i] = v[i-1] + m;
      v[i][0] = v[i-1][0] + m*k;
      
      for(Tint j = 1; j < m; j++)
        v[i][j] = v[i][j-1] + k;
    }
  
  for (Tint i = 0; i < n; i++)
    for (Tint j = 0; j < m; j++)
      for (Tint l = 0; l < k ; l++)
        v[i][j][l] = a;
}

template <class T>
Array3D<T>::Array3D(const Array3D &rhs)
  : nn(rhs.nn), mm(rhs.mm), kk(rhs.kk), v(nn>0 ? new T**[nn] : NULL)
{
  if (v)
    {
      v[0] = nn*mm>0 ? new T*[nn*mm] : NULL;
      v[0][0] = nn*mm*kk>0 ? new T[nn*mm*kk] : NULL;
    }
  
  for(Tint j = 1; j < mm; j++)
    v[0][j] = v[0][j-1] + kk;
  
  for(Tint i = 1; i < nn; i++)
    {
      v[i] = v[i-1] + mm;
      v[i][0] = v[i-1][0] + mm*kk;
      
      for(Tint j = 1; j < mm; j++)
        v[i][j] = v[i][j-1] + kk;
    }
  
  for (Tint i = 0; i < nn; i++)
    for (Tint j = 0; j < mm; j++)
      for (Tint l = 0; l < kk ; l++)
        v[i][j][l] = rhs[i][j][l];
}

template <class T>
Array3D<T> & Array3D<T>::operator=(const Array3D<T> &rhs)
{
  if (this != &rhs)
    {
      if (nn!=rhs.nn || mm!=rhs.mm || kk!=rhs.kk)
        {
          if (v != NULL)
            {
              delete[] (v[0][0]);
              delete[] (v[0]);
              delete[] (v);
            }
          
          nn=rhs.nn;
          mm=rhs.mm;
          kk=rhs.kk;

          v = nn>0 ? new T**[nn] : NULL;
          if (v)
            {
              v[0] = nn*mm>0 ? new T*[nn*mm] : NULL;
              v[0][0] = nn*mm*kk>0 ? new T[nn*mm*kk] : NULL;
            }
          
          for(Tint j = 1; j < mm; j++)
            v[0][j] = v[0][j-1] + kk;
  
          for(Tint i = 1; i < nn; i++)
            {
              v[i] = v[i-1] + mm;
              v[i][0] = v[i-1][0] + mm*kk;
              
              for(Tint j = 1; j < mm; j++)
                v[i][j] = v[i][j-1] + kk;
              
            }
        }
      
      for (Tint i = 0; i < nn; i++)
        for (Tint j = 0; j < mm; j++)
          for (Tint k = 0; k < kk ; k++)
            v[i][j][k] = rhs[i][j][k];
    }
  
  return *this;
}
template <class T>
Array3D<T> Array3D<T>::operator+(const Array3D<T> &rhs)
{
#ifdef DEBUG
  if (rhs.nn!=this->nn || rhs.mm!=this->mm || rhs.kk!=this->kk)
    {
      THROW("Array3D, inconsistant operation.");
    }
#endif
  
  Array3D<T> res(this->nn, this->mm, this->kk);
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      for (Tint k = 0; k<this->kk; ++k)
      res.v[i][j][k] = this->v[i][j][k] + rhs.v[i][j][k];
  
  return res;
}

template <class T>
Array3D<T> Array3D<T>::operator-(const Array3D<T> &rhs)
{
#ifdef DEBUG
  if (rhs.nn!=this->nn || rhs.mm!=this->mm || rhs.kk!=this->kk)
    {
      THROW("Array3D, inconsistant operation.");
    }
#endif
  
  Array3D<T> res(this->nn, this->mm, this->kk);
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      for (Tint k = 0; k<this->kk; ++k)
        res.v[i][j][k] = this->v[i][j][k] - rhs.v[i][j][k];
  
  return res;
}

template <class T>
Array3D<T> Array3D<T>::operator*(const T &a)
{
  Array3D<T> res(this->nn, this->mm, this->kk);
  for (Tint i = 0; i<this->nn; ++i)
    for (Tint j = 0; j<this->mm; ++j)
      for (Tint k = 0; k<this->kk; ++k)
        res.v[i][j][k] = this->v[i][j][k]*a;
  
  return res;
}

template <class T>
inline T** Array3D<T>::operator[](const Tint i)
{
  return v[i];
}

template <class T>
inline const T* const * Array3D<T>::operator[](const Tint i) const
{
  return v[i];
}

template <class T>
inline Tint Array3D<T>::size(const Tint dir) const
{
  switch(dir)
    {
    case 0 : 
      return nn;
      break;
    case 1 :
      return mm;
      break;
    case 2 :
      return kk;
    }
  return 0;
}

template <class T>
void Array3D<T>::resize(Tint newn, Tint newm, Tint newk)
{
  if (newn!=nn || newm!=mm || newk!=kk)
    {
      if (v != NULL)
        {
          delete[] (v[0][0]);
          delete[] (v[0]);
          delete[] (v);
        }
      
      nn = newn;
      mm = newm;
      kk = newk;

      v = nn>0 ? new T**[nn] : NULL;
      if (v)
        {
          v[0] = nn*mm>0 ? new T*[nn*mm] : NULL;
          v[0][0] = nn*mm*kk>0 ? new T[nn*mm*kk] : NULL;
        }
      
      for(Tint j = 1; j < mm; j++)
        v[0][j] = v[0][j-1] + kk;
      
      for(Tint i = 1; i < nn; i++)
        {
          v[i] = v[i-1] + mm;
          v[i][0] = v[i-1][0] + mm*kk;
          
          for(Tint j = 1; j < mm; j++)
            v[i][j] = v[i][j-1] + kk;
        }
    }
}

template <class T>
void Array3D<T>::assign(Tint newn, Tint newm, Tint newk, const T& a)
{
 if (newn!=nn || newm!=mm || newk!=kk)
    {
      if (v != NULL)
        {
          delete[] (v[0][0]);
          delete[] (v[0]);
          delete[] (v);
        }
      
      nn = newn;
      mm = newm;
      kk = newk;

      v = nn>0 ? new T**[nn] : NULL;
      if (v)
        {
          v[0] = nn*mm>0 ? new T*[nn*mm] : NULL;
          v[0][0] = nn*mm*kk>0 ? new T[nn*mm*kk] : NULL;
        }
      
      for(Tint j = 1; j < mm; j++)
        v[0][j] = v[0][j-1] + kk;
      
      for(Tint i = 1; i < nn; i++)
        {
          v[i] = v[i-1] + mm;
          v[i][0] = v[i-1][0] + mm*kk;
          
          for(Tint j = 1; j < mm; j++)
            v[i][j] = v[i][j-1] + kk;
        }
    }
 
 for (Tint i = 0; i < nn; i++)
   for (Tint j = 0; j < mm; j++)
     for (Tint l = 0; l < kk ; l++)
       v[i][j][l] = a;
}

#endif // ARRAY_HPP
