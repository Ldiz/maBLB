/**
 * @file   quad.hpp
 * @author Léonard Izarra <leonardizarra@gmail.com>
 * @date   Thu Dec  3 16:53:38 2009
 * 
 * @brief  Gauss-Hermite quadrature.
 * 
 * 
 */
#ifndef QUAD_HPP
#define QUAD_HPP

#include "globals.hpp"
#include "sarray.hpp"
#include <limits>
#include <cmath>

/**
 * @class Quad1D
 * @brief 1-D Gauss-Hermite quadrature.
 *
 *  This class contain nodes and weights of the
 *  Gauss-Hermite quadrature.
 */
template <Tint _order>
class Quad1D
{
public:
  Quad1D();
  
  /// @return Quadrature's order. 
  Tint order() const;

  Tfloat c0() const;

  typedef Siterator<_order> Iterator;
  
  /// @return \f$ c_i \f$
  /// \param i : \f$ i \in \{0, \ldots, N-1\} \f$
  Tfloat c(const Tint i) const;
  Tfloat c(const Iterator i) const;
  
  /// @return \f$ w_i \f$
  /// \param i : \f$ i \in \{0, \ldots, N-1\} \f$
  Tfloat w(const Tint  i) const;
  Tfloat w(const Iterator i) const;
 
  void rescale(double cs, double ws)
  {
    Iterator i;
    for (i=i.begin(); i!=i.end(); ++i)
      {
        m_c(i) *= cs;      
        m_w(i)  *= ws;
      }
  }
  
private:
  /// Compute \f$ c_i \f$ and \f$ w_i \f$
  void qgh(Sarray1D<_order> &c, Sarray1D<_order> &w);

  /* /// @var Quad1D::m_order Quadrature's order. 
   * Tint order; */
  
  /**
   * @var Quad1D::m_c
   * @brief Beams velocity.
   *
   *  \f$ c_i\;,i = \{0, \ldots, N-1\} \f$ is the \f$ N \f$
   *  roots of the Hermite polynomial \f$ \mathcal{H}_N \f$.
   */
  static Sarray1D<_order> m_c;
  
  /**
   * @var Quad1D::m_w
   * @brief Beams weights.
   *
   *  \f$ w_i\;,i = \{0, \ldots, N-1\} \f$ is the \f$ N \f$
   *  weights of the Gauss-Hermite quadrature, given by:
   *  \f[ w_i = \frac{N!}{(N\,\mathcal{H}_{N-1}(c_i))^2} \f]
   */
  static Sarray1D<_order> m_w;

  static Tfloat m_c0;
  
  static bool created;
};

template <Tint _order>
Sarray1D<_order>  Quad1D<_order>::m_c;

template <Tint _order>
Sarray1D<_order>  Quad1D<_order>::m_w;

template <Tint _order>
Tfloat Quad1D<_order>::m_c0;

template <Tint _order>
bool Quad1D<_order>::created = false;

/* Quad1D **********************************************/
/*******************************************************/
template <Tint _order>
Quad1D<_order>::Quad1D()
{
  if (!created)
    {
      // std::cout << "Quad1D<order> constructor." << std::endl;
      m_c.assign(_order,0.);
      m_w.assign(_order,0.);
      qgh(m_c, m_w);
      created = true;
    }
}

template <Tint _order>
Tint Quad1D<_order>::order() const
{
  return _order;
}

template <Tint _order>
Tfloat Quad1D<_order>::c0() const
{
  return m_c0;
}

template <Tint _order>
Tfloat Quad1D<_order>::c(const Tint i) const
{
  return m_c(i);
}

template <Tint _order>
Tfloat Quad1D<_order>::c(const Iterator i) const
{
  return m_c(i.i);
}

template <Tint _order>
Tfloat Quad1D<_order>::w(const Tint i) const
{
  return m_w(i);
}

template <Tint _order>
Tfloat Quad1D<_order>::w(const Iterator i) const
{
  return m_w(i.i);
}

template <Tint _order>
void Quad1D<_order>::qgh(Sarray1D<_order> &c, Sarray1D<_order> &w)
{
  const Tint MAXIT = 200;
  Tint its;
  
  const Tfloat EPS   = std::numeric_limits<Tfloat>::epsilon();
  const Tfloat PIM4  = powl(acosl(-1.),-1./4.);
   
  Tfloat p1, p2, p3, pp, z, z1;

  Tint n = c.size();
  Tint m = (n+1)/2;
  
  for (Tint i = 0; i < m; i++)
    {
      if (i == 0)
        {
          z = sqrtl(2.*(Tfloat)(n) + 1.)-1.85575*powl(2.*(Tfloat)(n)+1.,-0.16667);
        }
      else if (i == 1)
        {
          z -= 1.14*powl((Tfloat)(n),0.426)/z;
        }
      else if (i == 2)
        {
          z = 1.86*z-0.86*c[0];
        }
      else if (i == 3)
        {
          z = 1.91*z-0.91*c[1];
        }
      else
        {
          z = 2.0*z-c[i-2];
        }
      
      for (its = 0; its < MAXIT; its++)
        {
          p1=PIM4;
          p2=0.0;
          
          for (Tint j = 0; j < n; j++)
            {
              p3 = p2;
              p2 = p1;
              p1 = z*sqrtl(2./((Tfloat)(j)+1.))*p2-sqrtl((Tfloat)(j)/((Tfloat)(j)+1.))*p3;
            }
          
          pp = sqrtl(2.*(Tfloat)(n))*p2;
          z1 = z;
          z = z1-p1/pp;

          if (fabsl(z-z1) < EPS) break;
        }
      
      if (its >= MAXIT) THROW("Too many iterations in gauher");
      
      c[i]     = z;
      c[n-1-i] = -z;
      
      w[i]     = 2./(pp*pp);
      w[n-1-i] = w[i];
    }

  m_c0 = -c[n-1]*sqrtl(2.);

  for (Tint i = 0; i < n; i++)
    {
      c[i] = -c[i]*sqrtl(2.);
      w[i] = w[i]/sqrtl(acosl(-1.));
    }

  if (ODD(n))
    c[n/2] = 0;
}

/**
 * @class Quad2D
 * @brief 2-D Gauss-Hermite quadrature.
 */
template <Tint _order>
class Quad2D : public Quad1D<_order>
{  
public:
  Quad2D();

  typedef Siterator<_order> Iterator;
  
  Tfloat c(const Tint i, const Tint j, const Tint dir) const;
  Tfloat c(const Iterator i, const Iterator j, const Tint dir) const;

  Tfloat w(const Tint i, const Tint j) const;
  Tfloat w(const Iterator i, const Iterator j) const;
  
  void rescale(double cs, double ws)
  {
    Iterator i,j;
    for (i=i.begin(); i!=i.end(); ++i)
      for (j=j.begin(); j!=j.end(); ++j)
        {
          m_w(i,j)  *= ws;
          m_cx(i,j) *= cs;
          m_cy(i,j) *= cs;
        }
  }

private:
  static Sarray2D<_order> m_w, m_cx, m_cy;
  static bool created;
};

template <Tint _order>
Sarray2D<_order>  Quad2D<_order>::m_cx;

template <Tint _order>
Sarray2D<_order>  Quad2D<_order>::m_cy;

template <Tint _order>
Sarray2D<_order>  Quad2D<_order>::m_w;

template <Tint _order>
bool Quad2D<_order>::created = false;

/* Quad2D **********************************************/
/*******************************************************/
template <Tint _order>
Quad2D<_order>::Quad2D()
{
  Iterator i,j;
  if (!created)
    {
      for (i=i.begin(); i!=i.end(); ++i)
        for (j=j.begin(); j!=j.end(); ++j)
          {
            m_w(i,j) = Quad1D<_order>::w(i)*Quad1D<_order>::w(j);
            m_cx(i,j) = Quad1D<_order>::c(i);
            m_cy(i,j) = Quad1D<_order>::c(j);
          }
      
      created = true;
    }
}

template <Tint _order>
Tfloat Quad2D<_order>::c(const Tint i, const Tint j, const Tint dir) const
{
  switch (dir)
    {
    case 0:
      return m_cx(i,j);
      break;
    case 1:
      return m_cy(i,j);
    }
  return 0;
}

template <Tint _order>
Tfloat Quad2D<_order>::c(const Iterator i, const Iterator j, const Tint dir) const
{
  switch (dir)
    {
    case 0:
      return m_cx(i.i,j.i);
      break;
    case 1:
      return m_cy(i.i,j.i);
    }
  return 0;
}

template <Tint _order>
Tfloat Quad2D<_order>::w(const Tint i, const Tint j) const
{
  return m_w(i,j);
}

template <Tint _order>
Tfloat Quad2D<_order>::w(const Iterator i, const Iterator j) const
{
  return m_w(i.i,j.i);
}

/**
 * @class Quad3D
 * @brief 3-D Gauss-Hermite quadrature.
 */
template <Tint _order>
class Quad3D : public Quad1D<_order>
{  
public:
  Quad3D();

  typedef Siterator<_order> Iterator;
  
  Tfloat c(const Tint i, const Tint j, const Tint k, const Tint dir) const;
  Tfloat c(const Iterator i, const Iterator j, const Iterator k,
           const Tint dir) const;

  Tfloat w(const Tint i, const Tint j, const Tint k) const;
  Tfloat w(const Iterator i, const Iterator j, const Iterator k) const;

  void rescale(double cs, double ws)
  {  
    Iterator i,j,k;
    for (i=i.begin(); i!=i.end(); ++i)
      for (j=j.begin(); j!=j.end(); ++j)
        for (k=k.begin(); k!=k.end(); ++k)
          {
            m_w(i,j,k)  *= ws;              
            m_cx(i,j,k) *= cs;
            m_cy(i,j,k) *= cs;
            m_cz(i,j,k) *= cs;
          }
  }

private:
  static Sarray3D<_order> m_w, m_cx, m_cy, m_cz;
  static bool created;
};

template <Tint _order>
Sarray3D<_order>  Quad3D<_order>::m_cx;

template <Tint _order>
Sarray3D<_order>  Quad3D<_order>::m_cy;

template <Tint _order>
Sarray3D<_order>  Quad3D<_order>::m_cz;

template <Tint _order>
Sarray3D<_order>  Quad3D<_order>::m_w;

template <Tint _order>
bool Quad3D<_order>::created = false;


/* Quad3D **********************************************/
/*******************************************************/
template <Tint _order>
Quad3D<_order>::Quad3D()
{
  Iterator i,j,k;
  if (!created)
    {
      for (i=i.begin(); i!=i.end(); ++i)
        for (j=j.begin(); j!=j.end(); ++j)
          for (k=k.begin(); k!=k.end(); ++k)
            {
              m_w(i,j,k) = Quad1D<_order>::w(i)*
                Quad1D<_order>::w(j)*
                Quad1D<_order>::w(k);
              
              m_cx(i,j,k) = Quad1D<_order>::c(i);
              m_cy(i,j,k) = Quad1D<_order>::c(j);
              m_cz(i,j,k) = Quad1D<_order>::c(k);
            }
      
      created = true;
    }
}

template <Tint _order>
Tfloat Quad3D<_order>::c(const Tint i, const Tint j,
                         const Tint k, const Tint dir) const
{
  switch (dir)
    {
    case 0:
      return m_cx(i,j,k);
      break;
    case 1:
      return m_cy(i,j,k);
      break;
    case 2:
      return m_cz(i,j,k);
    }
  return 0;
}

template <Tint _order>
Tfloat Quad3D<_order>::c(const Iterator i, const Iterator j, const Iterator k,
                         const Tint dir) const
{
  switch (dir)
    {
    case 0:
      return m_cx(i.i,j.i,k.i);
      break;
    case 1:
      return m_cy(i.i,j.i,k.i);
      break;
    case 2:
      return m_cz(i.i,j.i,k.i);
    }
  return 0;
}

template <Tint _order>
Tfloat Quad3D<_order>::w(const Tint i, const Tint j, const Tint k) const
{
  return m_w(i,j,k);
}

template <Tint _order>
Tfloat Quad3D<_order>::w(const Iterator i, const Iterator j,
                         const Iterator k) const
{
  return m_w(i.i,j.i,k.i);
}

#endif // QUAD_HPP
