/**
 * @file   sarray.hpp
 * @author Léonard Izarra <leonardizarra@gmail.com>
 * @date   Thu Dec  3 16:49:08 2009
 * 
 * @brief  Symetric array.
 * 
 * 
 */
#ifndef SARRAY_HPP
#define SARRAY_HPP

#include "globals.hpp"
#include "array.hpp"

/**
 * @class Siterator
 * @brief 'Symetric' iterator.
 */
template <Tint _size> class Sarray1D;
template <Tint _size> class Sarray2D;
template <Tint _size> class Sarray3D;

template <Tint _order> class Quad1D;
template <Tint _order> class Quad2D;
template <Tint _order> class Quad3D;

template <Tint _size>
class Siterator
{
public:
  Siterator();
  Siterator(Tint a);
  Siterator(const Siterator<_size>& rhs);

  inline Tint size() const;
  inline Tint begin() const;
  inline Tint end() const;

  inline bool operator==(const Siterator<_size>& rhs);
  inline bool operator!=(const Siterator<_size>& rhs);
  inline bool operator>(const Siterator<_size>& rhs);
  inline bool operator>=(const Siterator<_size>& rhs);
  inline bool operator<(const Siterator<_size>& rhs);
  inline bool operator<=(const Siterator<_size>& rhs);

  inline Siterator<_size>& operator++();     // prefix ++
  inline Siterator<_size>& operator--();     // prefix --
  friend std::ostream&

  operator<<(std::ostream& out, const Siterator<_size>& rhs)
  { out << rhs.i;  return out; }
  
private:
  Tint i;
  friend class Sarray1D<_size>;
  friend class Sarray2D<_size>;
  friend class Sarray3D<_size>;
  friend class Quad1D<_size>;
  friend class Quad2D<_size>;
  friend class Quad3D<_size>;
};

/* Siterator *******************************************/
/*******************************************************/
/**
 * Constructor.
 * @param size Number of elements.
 */
template <Tint _size>
Siterator<_size>::Siterator()
  : i(-_size/2)
{ }

template <Tint _size>
Siterator<_size>::Siterator(Tint a)
  : i(a)
{ }

template <Tint _size>
Siterator<_size>::Siterator(const Siterator<_size>& rhs)
  : i(rhs.i)
{ }
  
template <Tint _size>
inline Tint Siterator<_size>::size() const
{
  return _size;
}

template <Tint _size>
inline Tint Siterator<_size>::begin() const
{
  return -_size/2;
}

template <Tint _size>
inline Tint Siterator<_size>::end() const
{
  return _size/2+1;
}

template <Tint _size>
inline bool Siterator<_size>::operator==(const Siterator<_size>& rhs)
{
  return this->i==rhs.i;
}

template <Tint _size>
inline bool Siterator<_size>::operator!=(const Siterator<_size>& rhs)
{
  return this->i!=rhs.i;
}

template <Tint _size>
inline bool Siterator<_size>::operator>(const Siterator<_size>& rhs)
{
  return this->i>rhs.i;
}

template <Tint _size>
inline bool Siterator<_size>::operator>=(const Siterator<_size>& rhs)
{
  return this->i>=rhs.i;
}

template <Tint _size>
inline bool Siterator<_size>::operator<(const Siterator<_size>& rhs)
{
  return this->i<rhs.i;
}

template <Tint _size>
inline bool Siterator<_size>::operator<=(const Siterator<_size>& rhs)
{
  return this->i<=rhs.i;
}

template <Tint _size>
inline Siterator<_size>& Siterator<_size>::operator++()
{
  if (EVEN(_size) && this->i == -1)
    ++(++(this->i));
  else
    ++(this->i);
  
  return *this;
}

template <Tint _size>
inline Siterator<_size>& Siterator<_size>::operator--()
{
  if (EVEN(_size) && this->i == 1)
    --(--(this->i));
  else
    --(this->i);
  
    return *this;
}

/**
 * @class Sarray1D
 * @brief 1D 'symetric' array.
 */
template <Tint _size>
class Sarray1D : public Array1D_float
{
public:
  Sarray1D();
  
  inline Tfloat & operator()(const Tint i);
  inline const Tfloat & operator()(const Tint i) const;

  typedef Siterator<_size> Iterator;
  
  inline Tfloat & operator()(const Iterator i);
  inline const Tfloat & operator()(const Iterator i) const;
};

/* 1-D Sarray ******************************************/
/*******************************************************/
/** 
 * Constructor.
 * @param size Number of elements.
 */
template <Tint _size>
Sarray1D<_size>::Sarray1D()
  : Array1D_float(_size)
{ }

template <Tint _size>
inline Tfloat & Sarray1D<_size>::operator()(const Tint i)
{
  Tint I = i;
  if (EVEN(_size) && i >= 0)
    I = i - 1;
  
  return this->operator[](I + _size/2);
}

template <Tint _size>
inline const Tfloat & Sarray1D<_size>::operator()(const Tint i) const
{
  Tint I = i;
  if (EVEN(_size) && i >= 0)
    I = i - 1;
  
  return this->operator[](I + _size/2);
}

template <Tint _size>
inline Tfloat & Sarray1D<_size>::operator()(const Iterator i)
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0)
    I = i.i - 1;
  
  return this->operator[](I + _size/2);
}

template <Tint _size>
inline const Tfloat & Sarray1D<_size>::operator()(const Iterator i) const
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0)
    I = i.i - 1;
  
  return this->operator[](I + _size/2);
}

/**
 * @class Sarray2D
 * @brief 2D 'symetric' array.
 */
template <Tint _size>
class Sarray2D : public Array2D_float
{
public:
  Sarray2D();

  inline Tfloat & operator()(const Tint i, const Tint j);
  inline const Tfloat & operator()(const Tint i, const Tint j) const;

  typedef Siterator<_size> Iterator;
  
  inline Tfloat & operator()(const Iterator i, const Iterator j);
  inline const Tfloat & operator()(const Iterator i, const Iterator j) const;
};

/* 2-D Sarray ******************************************/
/*******************************************************/
/** 
 * Constructor.
 * @param size Number of elements.
 */
template <Tint _size>
Sarray2D<_size>::Sarray2D()
  : Array2D_float(_size, _size)
{ }

template <Tint _size>
inline Tfloat & Sarray2D<_size>::operator()(const Tint i, const Tint j)
{
  Tint I = i;
  if (EVEN(_size) && i >= 0) I = i - 1;
  Tint J = j;
  if (EVEN(_size) && j >= 0) J = j - 1;

  return (*this)[I + _size/2][J + _size/2];
}

template <Tint _size>
inline const Tfloat & Sarray2D<_size>::operator()(const Tint i, const Tint j) const
{
  Tint I = i;
  if (EVEN(_size) && i >= 0) I = i - 1;
  Tint J = j;
  if (EVEN(_size) && j >= 0) J = j - 1;
    
  return (*this)[I + _size/2][J + _size/2];
}

template <Tint _size>
inline Tfloat & Sarray2D<_size>::operator()(const Iterator i, const Iterator j)
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0) I = i.i - 1;
  Tint J = j.i;
  if (EVEN(_size) && j.i >= 0) J = j.i - 1;
  
  return (*this)[I + _size/2][J + _size/2];
}

template <Tint _size>
inline const Tfloat & Sarray2D<_size>::operator()(const Iterator i, const Iterator j) const
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0) I = i.i - 1;
  Tint J = j.i;
  if (EVEN(_size) && j.i >= 0) J = j.i - 1;

  return (*this)[I + _size/2][J + _size/2];
}


/**
 * @class Sarray3D
 * @brief 3D 'symetric' array.
 */
template <Tint _size>
class Sarray3D : public Array3D_float
{
public:
  Sarray3D();

  inline Tfloat & operator()(const Tint i, const Tint j, const Tint k);
  inline const Tfloat & operator()(const Tint i, const Tint j, const Tint k) const;
  
  typedef Siterator<_size> Iterator;
  
  inline Tfloat & operator()(const Iterator i, const Iterator j, const Iterator k);
  inline const Tfloat & operator()(const Iterator i, const Iterator j, const Iterator k) const;
};

/* 3-D Sarray ******************************************/
/*******************************************************/
/** 
 * Constructor.
 * @param size Number of elements.
 */
template <Tint _size>
Sarray3D<_size>::Sarray3D()
  : Array3D_float(_size, _size, _size)
{ }

template <Tint _size>
inline Tfloat & Sarray3D<_size>::operator()(const Tint i, const Tint j, const Tint k)
{
  Tint I = i;
  if (EVEN(_size) && i >= 0) I = i - 1;
  Tint J = j;
  if (EVEN(_size) && j >= 0) J = j - 1;
  Tint K = k;
  if (EVEN(_size) && k >= 0) K = k - 1;
 
  return (*this)[I + _size/2][J + _size/2][K + _size/2];
}

template <Tint _size>
inline const Tfloat & Sarray3D<_size>::operator()(const Tint i, const Tint j, const Tint k) const
{
  Tint I = i;
  if (EVEN(_size) && i >= 0) I = i - 1;
  Tint J = j;
  if (EVEN(_size) && j >= 0) J = j - 1;
  Tint K = k;
  if (EVEN(_size) && k >= 0) K = k - 1;
  
  return (*this)[I + _size/2][J + _size/2][K + _size/2];
}

template <Tint _size>
inline Tfloat & Sarray3D<_size>::operator()
  (const Iterator i, const Iterator j, const Iterator k)
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0) I = i.i - 1;
  Tint J = j.i;
  if (EVEN(_size) && j.i >= 0) J = j.i - 1;
  Tint K = k.i;
  if (EVEN(_size) && k.i >= 0) K = k.i - 1;
  
  return (*this)[I + _size/2][J + _size/2][K + _size/2];
}

template <Tint _size>
inline const Tfloat & Sarray3D<_size>::operator()
  (const Iterator i, const Iterator j, const Iterator k) const
{
  Tint I = i.i;
  if (EVEN(_size) && i.i >= 0) I = i.i - 1;
  Tint J = j.i;
  if (EVEN(_size) && j.i >= 0) J = j.i - 1;
  Tint K = k.i;
  if (EVEN(_size) && k.i >= 0) K = k.i - 1;
  
  return (*this)[I + _size/2][J + _size/2][K + _size/2];
}

#endif // SARRAY_HPP
