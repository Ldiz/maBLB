/// \file   vspace.hpp
/// \author Léonard de Izarra <leonardizarra@gmail.com>
/// \date   Mon Jun 14 13:42:58 2010

#ifndef _VSPACE_H_
#define _VSPACE_H_

#include "globals.hpp"

/// \class Vspace
/// \bref Velocity Space template class.
/// \param T_D the dimension of the simulation. 
/// \param T_N the total number of discretes velocity.
template<size_t T_D, size_t T_N> 
class Vspace {
public:

  /// Inititialisation: load velocity space from file.
  void load (const char* inputFile) {
    std::stringstream fileT_Name; fileT_Name << inputFile;
    std::fstream in;
    in.open(fileT_Name.str().c_str(), std::fstream::in);
    if (!in) {
      std::cerr << "Erreur: impossible d'ouvrir " << inputFile << "\n";
      exit(8);
    }

    in >> m_c0;
    m_c0 = 1./m_c0;

    for (size_t index = 0; index < T_N; ++index) {
      for (size_t axis = 0; axis < T_D; ++axis) {
        in >> m_v[index][axis];
      } //~ for axis
      in >> m_w[index];
    }  //~ for index
    
    for (size_t index = 0; index < T_N; ++index) {
      double v2 = 0.;
      for (size_t axis = 0; axis < T_D; ++axis) {

        if (m_v[index][axis] == 0) {
          m_vunit[index][axis] = 0;
        } //~ if
        else {
          m_vunit[index][axis] = m_v[index][axis] / std::abs(m_v[index][axis]);
        } //~ else

        v2 += m_v[index][axis] * m_v[index][axis];
        m_vabs[index][axis] = std::abs(m_v[index][axis]);
      }//~ for axis
      m_v2[index] = v2; 
    } //~ for index

    /// c02 is the reference temperature.
    m_c02   = m_c0*m_c0;

    /// Some precomputed constants.
    m_k     = 1./m_c02;
    m_kon2  = m_k/2.;
    m_k2    = m_k*m_k;
    m_k2on2 = m_k2/2.;
    m_k3    = m_k*m_k*m_k;
    m_k3on6 = m_k3/6.; 

  } //~ load()
  
  /// Size accessor -- The number of discrete velocities.
  size_t size() const {
    return T_N;
  }
  
  /// Velocity accessor.
  double v (size_t index, size_t axis) const {
    return m_v[index][axis];
  }

  /// Squared velocity accessor.
  double v2 (size_t index) const {
    return m_v2[index];
  }

  /// Normalised velocity accessor -- The beam's direction.
  double vunit (size_t index, size_t axis) const {
    return m_vunit[index][axis];
  }

  /// Normalised velocity accessor -- The beam's direction.
  double vabs (size_t index, size_t axis) const {
    return m_vabs[index][axis];
  }

  /// Weight accesor.
  double w (size_t index) const {
    return m_w[index];
  }

  /// Maximal velocity accessor -- Physically, the speed of the sound.
  double c0 () const {
    return m_c0;
  }

  /// Constants accessors.
  double c02 () const {
    return m_c02;
  }
  double k () const {
    return m_k;
  }
  double kon2 () const {
    return m_kon2;
  }
  double k2 () const {
    return m_k2;
  }
  double k2on2 () const {
    return m_k2on2;
  }
  double k3 () const {
    return m_k3;
  } 
  double k3on6 () const {
    return m_k3on6;
  }

private:
  /// Data
  std::array<std::array<double,T_D>,T_N> m_v;
  std::array<double,T_N> m_w;
  double m_c0; 

  std::array<double,T_N> m_v2;
  std::array<std::array<double,T_D>,T_N> m_vunit;
  std::array<std::array<double,T_D>,T_N> m_vabs;
 
  /// Some constants.
  double m_c02, m_k, m_kon2, m_k2, m_k2on2, m_k3, m_k3on6;
};

#endif /* _VSPACE_H_ */


