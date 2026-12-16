/// \file   node.hpp
/// \author Léonard de Izarra <leonardizarra@gmail.com>
/// \date   Tue Jun 22 18:47:26 2010

#ifndef _NODE_H_
#define _NODE_H_

#include "globals.hpp"
#include "vspace.hpp"

/// \class Node
/// \bref Abstract base class for lattice nodes.
/// This classe should be differentiaded into Solide_Node, 
/// Fluid_Node, etc ... for built simulations.
/// \param T_D the dimension of the simulation. 
/// \param T_N the total number of discretes velocity.
template<size_t T_D, size_t T_N>
class Node {
public:
  /// Ctor.
  Node () { }
  /// Dtor.
  virtual ~Node () { }

  /// Node type accessor (every concrete node must provide it).
  virtual node_type type () = 0;

  /// Velocity space.
  Vspace<T_D, T_N> vspace;

  // Default implementations: setters do nothing, accessors return 0.
  // (Before: empty bodies without return -> undefined behaviour.)

  /// Distribution function accessor.
  virtual double f (size_t /*index*/) { return 0.; }
  /// Distribution function setter.
  virtual void set_f (size_t /*index*/, double /*value*/) { }
  /// Density accessor.
  virtual double rho () { return 0.; }
  /// Density setter.
  virtual void set_rho (double /*value*/) { }
  /// Referece density accessor.
  virtual double rho0 () { return 0.; }
  /// Referance density setter.
  virtual void set_rho0 (double /*value*/) { }
  /// Macroscopic velocity accessor.
  virtual double u (size_t /*axis*/) { return 0.; }
  /// Macroscopic velocity setter.
  virtual void set_u (size_t /*axis*/, double /*value*/) { }
  /// Temperature accessor.
  virtual double theta () { return 0.; }
  /// Temperature setter.
  virtual void set_theta (double /*value*/) { }
  /// Reference temperature accessor (this temperature can't be modified).
  virtual double theta0 () { return vspace.c02(); }
  /// External force density accessor.
  virtual double Fext (size_t /*axis*/) { return 0.; }
  /// External force density setter.
  virtual void set_Fext (size_t /*axis*/, double /*value*/) { }
  /// Collision freqency accessor.
  virtual double omega () { return 0.; }
  /// Collision freqency setter.
  virtual void set_omega0 (double /*value*/) { }

  /// Compute \f$\rho\f$ from distribution function.
  virtual void compute_rho () { }
  /// Compute \f$u_{axis}\f$ component from distribution function.
  virtual void compute_u (size_t /*axis*/) { }
  /// Compute \f$\theta\f$ from distribution function.
  virtual void compute_theta () { }
  /// Compute the heat flux \f$\vec{q}\f$ from distribution function.
  virtual double compute_q (size_t /*axis*/) { return 0.; }
  /// Compute \f$\rho\f$, \f$\vec{u}\f$ and \f$\theta\f$ from distribution function.
  virtual void compute_macros () { }
  /// Compute \f$f_{i}^{eq}\f$ from macroscopic fields (Momenta).
  virtual double compute_eq (size_t /*index*/) { return 0.; }

  /// Normal accessor (only for boundary nodes).
  virtual double normal (size_t /*axis*/) { return 0.; }
  /// Normal setter(only for boundary nodes).
  virtual void set_normal (size_t /*axis*/, double /*value*/) { }

  /// The collide procedure.
  virtual void collide () = 0;

}; //~ class Node

/// \class Fluid_Node
/// Fluid node class.
/// \param T_D the dimension of the simulation. 
/// \param T_N the total number of discretes velocity.
template<size_t T_D, size_t T_N>
class Fluid_Node : public Node<T_D, T_N> {
public:
  /// Ctor
  Fluid_Node () : m_node_type (Fluid) { }
  /// Dtor
  virtual ~Fluid_Node () { }

  /// Node type accessor.
  node_type type () {
    return m_node_type;
  } //~ type ()

  /// Distribution function accessor.  
  double f (size_t index) { 
    return m_f[index]; 
  } //~ f ()

  /// Distribution function setter.
  void set_f (size_t index, double value) { 
    m_f[index] = value; 
  } //~ set_f ()

  /// Reference density accessor.  
  double rho0 () { 
    return m_rho0;
  } //~ rho0 () 
  
  /// Reference density setter.
  void set_rho0 (double value) { 
    m_rho0 = value; 
  } //~ set_rho0 ()

  /// Density accessor.  
  double rho () { 
    return m_rho;
  } //~ rho ()

  /// Density setter.
  void set_rho (double value) { 
    m_rho = value; 
  } //~ set_rho ()

  /// Macroscopic velocity accessor.  
  double u (size_t axis) { 
    return m_u[axis]; 
  } //~ u ()

  /// Macroscopic velocity setter.
  void set_u (size_t axis, double value) { 
    m_u[axis] = value; 
  } //~ set_u ()

  /// Temperature accessor.  
  double theta () { 
    return m_theta;
  } //~ theta ()

  /// Temperature setter.
  void set_theta (double value) { 
    m_theta = value; 
  } //~ set_theta ()

  /// Temperature accessor.  
  double theta0 () { 
    return Node<T_D,T_N>::vspace.c02();
  } //~ theta0 ()

  /// External force density accessor.  
  double Fext (size_t axis) { 
    return m_Fext[axis];
  } //~  Fext  ()

  /// External force density setter.
  void set_Fext (size_t axis, double value) { 
    m_Fext[axis] = value; 
  } //~ set_Fext ()

  /// Collision freqency accessor.
  /// Compute the local collision frequency. 
  /// \todo Documenter cette fonction. 
  double omega () { 
    return m_omega0*(m_rho*std::sqrt(m_theta))/(m_rho0*Node<T_D,T_N>::vspace.c0());
  } //~ omega ()

  /// Reference collision freqency setter.
  void set_omega0 (double value) { 
    m_omega0 = value; 
  } //~ set_omega0 ()

  /// Compute \f$\rho\f$ from distribution function.
  /// \todo Documenter cette fonction.
  void compute_rho () {
    double a_rho = 0.; 
    for(size_t index = 0; index < T_N; ++index) {
      a_rho += m_f[index];
    } //~ for index
    m_rho = a_rho;
  } //~ compute_rho ()

  /// Compute \f$u_{axis}\f$ component from distribution function. 
  /// \todo Documenter cette fonction.
  void compute_u (size_t axis) {
    double a_u = 0.;
    for(size_t index = 0; index < T_N; ++index) {
      a_u += Node<T_D,T_N>::vspace.v(index,axis) * m_f[index];
    } //~ for index
    m_u[axis] = (a_u - m_Fext[axis]/2)/ m_rho;
  } //~ compute_u ()

  /// Compute \f$\theta\f$ from distribution function.  
  /// \todo Documenter cette fonction.
  void compute_theta () {
    double a_theta = 0.;
    for(size_t index = 0; index < T_N; ++index) {
      a_theta += Node<T_D,T_N>::vspace.v2(index) * m_f[index];
    } //~ for index
    double u2 = 0.;
    for (size_t axis = 0; axis < T_D; ++axis) {
      u2 += m_u[axis] * m_u[axis];
    } //~ for axis
    m_theta = (a_theta / m_rho - u2) / (double)T_D;
  } //~ compute_theta ()

  double compute_q (size_t axis) {
    double a_q = 0.;
    for(size_t index = 0; index < T_N; ++index) {
      a_q += Node<T_D,T_N>::vspace.v(index,axis) * Node<T_D,T_N>::vspace.v2(index) * m_f[index];
    } //~ for index 
    double u2 = 0.;
    for (size_t a_axis = 0; a_axis < T_D; ++a_axis) {
      u2 += m_u[a_axis] * m_u[a_axis];
    } //~ for axis
    return (a_q - ((double)T_D*m_theta + u2)*m_u[axis]);
  } //~ compute_q ()

  /// Compute \f$\rho\f$, \f$\vec{u}\f$ and \f$\theta\f$ from distribution function. 
  /// \todo Documenter cette fonction.
  void compute_macros () {
    compute_rho();
    for (size_t axis = 0; axis < T_D; ++axis) {
      compute_u(axis); 
    } //~ for axis
    compute_theta();
  } //~ compute_macros()

  /// Compute \f$f_{i}^{eq}\f$ from macroscopic fields (Momenta). 
  /// \todo Documenter cette fonction.
  double compute_eq (size_t index) {
    double u2 = 0., vu = 0.;
    for (size_t axis = 0; axis < T_D; ++axis) {
      u2 += (m_u[axis] + m_Fext[axis] / (omega() * m_rho))*
        (m_u[axis] + m_Fext[axis] / (omega() * m_rho));
      vu += Node<T_D,T_N>::vspace.v(index,axis) * (m_u[axis] + m_Fext[axis] / (omega() * m_rho));
    } //~ for axis
    
    double vu2 = vu*vu;
    double vu3 = vu2*vu;

    double v2    = Node<T_D,T_N>::vspace.v2(index);
    double w     = Node<T_D,T_N>::vspace.w(index);
    double k     = Node<T_D,T_N>::vspace.k();
    double kon2  = Node<T_D,T_N>::vspace.kon2();
    double k2    = Node<T_D,T_N>::vspace.k2();
    double k2on2 = Node<T_D,T_N>::vspace.k2on2();
    double k3    = Node<T_D,T_N>::vspace.k3();  
    double k3on6 = Node<T_D,T_N>::vspace.k3on6();
    
    /// f^eq with N = 1 Isothermal
    //return w * m_rho * (1. + k*vu);

    /// f^eq with N = 2 Isothermal
    //return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2);

    /// f^eq with N = 2
    //    return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2 + kon2*(m_theta - theta0())*(k*v2 - T_D));

    /// f^eq with N = 3
    return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2 - k2on2*vu*u2 + k3on6*vu3
                        + kon2*(m_theta - theta0())*(k*v2 - T_D) 
                        + k2on2*(m_theta - theta0())*(k*v2 - 2*T_D)*vu);
  } //~ compute_eq

  /// The collide procedure. 
  /// \todo Documenter cette fonction. Operateur BGK
  void collide () {  
    for(size_t index = 0; index < T_N; ++index) {
      m_f[index] *= 1. - omega();
      m_f[index] += omega() * compute_eq(index);
    } //~ for index
  } //~ collide()

private:
  /// Distribution function.
  std::array<double, T_N> m_f;
  /// Reference collision freqency \f$\omega_0 = \frac{1}{\tau_0}\f$ 
  /// where \f$\tau_0\f$ is the reference relaxation time.
  double m_omega0;
  /// \f$\rho_0\f$ : Reference density.
  double m_rho0;
  /// \f$\rho\f$ : Density.
  double m_rho;
  /// \f$\vec{u}\f$ : Macroscopic velocity.
  std::array<double, T_D> m_u;
  /// \f$\equiv \theta = \frac{k_B T}{m}\f$ where \f$T\f$ is the Temperature.
  double m_theta;
  /// External force density.
  std::array<double, T_D> m_Fext;
  /// Node type.
  node_type m_node_type;

}; //~ class Fluid_Node


/// \class Bound_Node
/// Boundary node class.
/// \param T_D the dimension of the simulation. 
/// \param T_N the total number of discretes velocity.
template<size_t T_D, size_t T_N>
class Bound_Node : public Node<T_D, T_N> {
public:
  /// Ctor.
  Bound_Node () : m_node_type (Bound) { }
  /// Dtor.
  virtual ~Bound_Node () { }
  
  /// Node type accessor.
  node_type type () {
    return m_node_type;
  } //~ type ()

  /// Normal accessor.
  double normal (size_t axis) {
    return m_normal[axis];
  } //~ normal ()

  /// Normal setter.
  void set_normal (size_t axis, double value) {
    m_normal[axis] = value;
  } //~ set_normal ()

  /// Distribution function accessor.  
  double f (size_t index) { 
    return m_f[index]; 
  } //~ f ()

  /// Distribution function setter.
  void set_f (size_t index, double value) { 
    m_f[index] = value; 
  } //~ set_f ()

  /// Reference density accessor.  
  double rho0 () { 
    return m_rho0;
  } //~ rho0 ()
  
  /// Reference density setter.
  void set_rho0 (double value) { 
    m_rho0 = value; 
  } //~ set_rho0 ()

  /// Density accessor.  
  double rho () { 
    return rho0();//m_rho;
  } //~ rho ()

  /// Density setter.
  void set_rho (double value) { 
    m_rho = value; 
  } //~ set_rho ()

  /// Macroscopic velocity accessor.  
  double u (size_t axis) { 
    return m_u[axis];
  } //~ u ()

  /// Macroscopic velocity setter.
  void set_u (size_t axis, double value) { 
    m_u[axis] = value;
  } //~ set_u ()

  /// Temperature accessor.  
  double theta () { 
    return theta0();//m_theta;
  } //~ theta ()

  /// Temperature setter.
  void set_theta (double value) { 
    m_theta = value; 
  } //~ set_theta ()

  /// Reference temperature accessor.  
  double theta0 () { 
    return Node<T_D,T_N>::vspace.c02();
  } //~ theta0 ()

  /// Heat flux is not computed on boundary nodes.
  double compute_q (size_t /*axis*/) { return 0.; }

  /// Compute rho from distribution function.
  /// \todo Documenter cette fonction.
  void compute_rho () {
    double a_rho = 0.; 
    for(size_t index = 0; index < T_N; ++index) {
      a_rho += m_f[index];
    } //~ for index
    m_rho = a_rho;
  } //~ compute_rho ()

  /// Compute \f$u_{axis}\f$ component from distribution function.
  void compute_u (size_t axis) { 
  } //~ compute_u ()
 
  /// Compute \f$\theta\f$ from distribution function.
  void compute_theta () { 
  } //~ compute_theta ()

  /// Compute \f$\rho\f$, \f$\vec{u}\f$ and \f$\theta\f$ from distribution function.
  void compute_macros () { 
    compute_rho();
  } //~ compute_macros ()

  /// Compute \f$f_{i}^{eq}\f$ from macroscopic fields (Momenta).  
  /// \todo Documenter cette fonction.
  double compute_eq (size_t index) {

    double u2 = 0., vu = 0.;
    for (size_t axis = 0; axis < T_D; ++axis) {
      u2 += std::pow(m_u[axis],2);
      vu += Node<T_D,T_N>::vspace.v(index,axis) * (m_u[axis]);
    } //~ for axis

    double vu2 = vu*vu;
    double vu3 = vu2*vu;

    double v2    = Node<T_D,T_N>::vspace.v2(index);
    double w     = Node<T_D,T_N>::vspace.w(index);
    double k     = Node<T_D,T_N>::vspace.k();
    double kon2  = Node<T_D,T_N>::vspace.kon2();
    double k2    = Node<T_D,T_N>::vspace.k2();
    double k2on2 = Node<T_D,T_N>::vspace.k2on2();
    double k3    = Node<T_D,T_N>::vspace.k3();  
    double k3on6 = Node<T_D,T_N>::vspace.k3on6();
   
    /// f^eq with N = 1 Isothermal
    //return w * m_rho * (1. + k*vu);

    /// f^eq with N = 2 Isothermal
    //return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2);

    /// f^eq with N = 2
    //return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2 + kon2*(m_theta - theta0())*(k*v2 - T_D));

    /// f^eq with N = 3
      return w * m_rho * (1. + k*vu + k2on2*vu2  - kon2*u2 - k2on2*vu*u2 + k3on6*vu3
                          + kon2*(m_theta - theta0())*(k*v2 - T_D) 
                          + k2on2*(m_theta - theta0())*(k*v2 - 2*T_D)*vu);
  } //~ compute_eq ()

  /// The collide procedure.
  /// \todo Documenter cette fonction.
  /// Maxwell diffuse reflection: the outgoing populations (vn > 0) are
  /// replaced by a wall equilibrium scaled so that the mass flux through
  /// the wall is zero:
  ///   sum_{vn<0} |vn| f_i = (num/denom) * sum_{vn>0} |vn| f_i^eq
  /// with vn = (v_i - u_wall) . n  (n points towards the fluid).
  void collide () {

    double num = 0., denom = 0.;
    for (size_t index = 0; index < T_N; ++index) {
      double vn = relative_vn(index);
      if (vn < 0) {             // incoming: fluid -> wall
        num += -vn * m_f[index];
      } else if (vn > 0) {      // outgoing: wall -> fluid
        denom += vn * compute_eq(index);
      }
    } //~ for index

    if (denom <= 0.) return;    // no outgoing beam: nothing to reflect
    double ratio = num / denom;

    for (size_t index = 0; index < T_N; ++index) {
      if (relative_vn(index) > 0) {
        m_f[index] = ratio * compute_eq(index);
      }
    } //~ for index

  }//~ collide ()

private:
  /// Normal component of the beam velocity relative to the wall:
  /// \f$ (\vec{v}_i - \vec{u}) \cdot \vec{n} \f$.
  double relative_vn (size_t index) {
    double vn = 0.;
    for (size_t axis = 0; axis < T_D; ++axis) {
      vn += (Node<T_D,T_N>::vspace.v(index,axis) - m_u[axis]) * m_normal[axis];
    } //~ for axis
    return vn;
  }

  /// Distribution function.
  std::array<double, T_N> m_f;
  /// \f$\rho_0\f$ : Reference density.
  double m_rho0;
  /// \f$\rho\f$ : Density.
  double m_rho;
  /// \f$\vec{u}_{(\vec{n},\vec{t})}\f$ : Imposed macroscopic velocity.
  /// \f$\vec{u}_{(\vec{n},\vec{t})}\f$ is expressed in the  \f${(\vec{n},\vec{t})}\f$
  /// basis, where the tangant vector \f$\vec{t}\f$ is build by a \f$\frac{\pi}{2}\f$ 
  /// rotation of the normal vector \f$\vec{n}\f$ in the xOy plan.
  std::array<double, T_D> m_u;
  /// \f$\equiv \theta = \frac{k_B T}{m}\f$ where \f$T\f$ is the Temperature.
  double m_theta;
  /// Normal to boundary.
  std::array<double, T_D> m_normal;
  /// Node type.
  node_type m_node_type;

}; //~ class Bound_Node

/// \class Solid_Node
/// Solid node class.
/// \param T_D the dimension of the simulation. 
/// \param T_N the total number of discretes velocity.
template<size_t T_D, size_t T_N>
class Solid_Node : public Node<T_D, T_N> {
public:
  /// Ctor
  Solid_Node () : m_node_type (Solid) { }
  /// Dtor
  virtual ~Solid_Node () { }
  
  /// Node type accessor.
  node_type type () {
    return m_node_type;
  } //~ type ()

  /// Distribution function accessor.  
  double f (size_t index) { 
    return Node<T_D,T_N>::vspace.w(index);;
  } //~ f ()

  /// Distribution function setter.
  void set_f (size_t index, double value) { 
  } //~ set_f ()

  /// Reference density accessor.  
  double rho0 () { 
    return 1.;
  } //~ rho0 () 
  
  /// Reference density setter.
  void set_rho0 (double value) { 
  } //~ set_rho0 ()

  /// Density accessor.  
  double rho () { 
    return 1.;
  } //~ rho ()

  /// Density setter.
  void set_rho (double value) {
  } //~ set_rho ()

  /// Macroscopic velocity accessor.  
  double u (size_t axis) { 
    return 0.; 
  } //~ u ()

  /// Macroscopic velocity setter.
  void set_u (size_t axis, double value) { 
  } //~ set_u ()

  /// Temperature accessor.  
  double theta () { 
    return Node<T_D,T_N>::vspace.c02();
  } //~ theta ()

  /// Temperature setter.
  void set_theta (double value) { 
  } //~ set_theta ()

  /// Temperature accessor.  
  double theta0 () { 
    return Node<T_D,T_N>::vspace.c02();
  } //~ theta0 ()

  /// No heat flux in solid nodes.
  double compute_q (size_t /*axis*/) { return 0.; }

  /// Collision freqency accessor (no collision in solid nodes).
  double omega () {
    return 0.;
  } //~ omega ()
  
  /// Collision freqency setter.
  void set_omega0 (double value) { 
  } //~ set_omega0 ()

  /// Compute \f$\rho\f$ from distribution function.
  void compute_rho () {
  } //~ compute_rho ()

  /// Compute \f$u_{axis}\f$ component from distribution function.
  void compute_u (size_t axis) { 
  } //~ compute_u ()

  /// Compute \f$\theta\f$ from distribution function.
  void compute_theta () {
  } //~ compute_theta ()

  /// Compute \f$\rho\f$, \f$\vec{u}\f$ and \f$\theta\f$ from distribution function.
  void compute_macros () {
  } //~ compute_macros()
  
  /// Compute \f$f_{i}^{eq}\f$ from macroscopic fields (Momenta).
  /// Consistent with f(): rho = 1, u = 0, theta = theta0  =>  f^eq = w_i.
  double compute_eq (size_t index) {
    return Node<T_D,T_N>::vspace.w(index);
  } //~ compute_eq ()

  /// The collide procedure.
  void collide () {
  } //~ collide()

private:
  /// Node type.
  node_type m_node_type;
 
}; //~ class Solid_Node
 
#endif /* _NODE_H_ */
