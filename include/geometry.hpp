/**
 * @file   geometry.hpp
 * @author Léonard de Izarra <leonardizarra@gmail.com>
 * @date   Wed Jun  2 20:57:13 2010
 * 
 * @brief  
 * 
 * 
 */

#ifndef _GEOMETRY_H_
#define _GEOMETRY_H_

#include "globals.hpp"

#include "array.hpp"
#include <array>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>
#include <ctime>
#include <limits>

/**
 * @class Geom
 * 
 */
class Geom 
{
public:  
  /// Default Ctor. -- Creat an empty geometry.
  Geom () : m_lx(0), m_ly(0), m_lz(0) { }

  /// Ctor. -- Creat geometry from picture created with the png2txt script.
  Geom (const char* inputFile) {
    std::stringstream fileName; fileName << inputFile;
    std::fstream in; in.open(fileName.str().c_str(), std::fstream::in);
    
    in >> m_lx  >> m_ly  >> m_lz;

    m_geom.assign(m_lx, m_ly, m_lz, Fluid);
    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});

    for (int k=0; k != m_lz; ++k) 
      for (int j=0; j != m_ly; ++j) 
        for (int i=0; i != m_lx; ++i) 
          {
            int value; 
            in >> value;
            m_geom[i][j][k] = static_cast<node_type>(value);
          }

    in.close();
  }

  /// Ctor. -- Creat an empty geometry of size (lx,ly,lz).  
  Geom (size_t lx, size_t ly, size_t lz) 
    : m_lx(lx), m_ly(ly), m_lz(lz)
  {
    m_geom.assign(m_lx, m_ly, m_lz, Fluid);  
     

    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});
    
  }

  void set_node_type (size_t iX, size_t iY, size_t iZ, node_type NodeType) {
    m_geom[iX][iY][iZ] = NodeType;
  }

  void creat_boundary () {

    m_geom_tmp = m_geom;

    for(;;)
      {
        //~ Make the geometry clean ...
        for (int i=0; i != m_lx; ++i) 
          for (int j=0; j != m_ly; ++j) 
            for (int k=0; k != m_lz; ++k) 
              {
                int inext  = (i + 1 + 2*m_lx)%m_lx;
                int ipre   = (i - 1 + 2*m_lx)%m_lx;
                int jnext  = (j + 1 + 2*m_ly)%m_ly;
                int jpre   = (j - 1 + 2*m_ly)%m_ly;
                int knext  = (k + 1 + 2*m_lz)%m_lz;
                int kpre   = (k - 1 + 2*m_lz)%m_lz;
              
                if (m_geom[i][j][k] == Solid && 
                    ((m_geom[ipre][j][k] == Fluid && m_geom[inext][j][k] == Fluid) || 
                     (m_geom[i][jpre][k] == Fluid && m_geom[i][jnext][k] == Fluid) ||
                     (m_geom[i][j][kpre] == Fluid && m_geom[i][j][knext] == Fluid) ))
                  {
                    m_geom_tmp[i][j][k] = Fluid;    
                  }
               
              }
        if (same_geometry(m_geom, m_geom_tmp)) 
          break;

        m_geom = m_geom_tmp;
      }

    for(;;)
      {
        //~ Make the geometry clean ...
        for (int i=0; i != m_lx; ++i) 
          for (int j=0; j != m_ly; ++j) 
            for (int k=0; k != m_lz; ++k) 
              {
                int inext  = (i + 1 + 2*m_lx)%m_lx;
                int ipre   = (i - 1 + 2*m_lx)%m_lx;
                int jnext  = (j + 1 + 2*m_ly)%m_ly;
                int jpre   = (j - 1 + 2*m_ly)%m_ly;
                int knext  = (k + 1 + 2*m_lz)%m_lz;
                int kpre   = (k - 1 + 2*m_lz)%m_lz;
              
              
                if (m_geom[i][j][k] == Fluid && 
                    ((m_geom[ipre][j][k] == Solid && m_geom[inext][j][k] == Solid) || 
                     (m_geom[i][jpre][k] == Solid && m_geom[i][jnext][k] == Solid) ||
                     (m_geom[i][j][kpre] == Solid && m_geom[i][j][knext] == Solid) ))
                  {
                    m_geom_tmp[i][j][k] = Solid;    
                  }
              }
        if (same_geometry(m_geom, m_geom_tmp)) 
          break;

        m_geom = m_geom_tmp;
      }
    //~ Now, creat boundaries and find normals ...
    for (int i = 0; i != m_lx; ++i) 
      for (int j = 0; j != m_ly; ++j) 
        for (int k = 0; k != m_lz; ++k) 
          {  
            int inext  = (i + 1 + 2*m_lx)%m_lx;
            int ipre   = (i - 1 + 2*m_lx)%m_lx;
                
            if (m_geom[i][j][k] == Solid && m_geom[ipre][j][k] == Fluid)
              {
                m_geom[i][j][k] = Bound;
                m_normal[i][j][k][0] = -1;
              }
            else if (m_geom[i][j][k] == Solid && m_geom[inext][j][k] == Fluid)
              {
                m_geom[i][j][k] = Bound;
                m_normal[i][j][k][0] = 1;
              }

            int jnext  = (j + 1 + 2*m_ly)%m_ly;
            int jpre   = (j - 1 + 2*m_ly)%m_ly;
            
            if ((m_geom[i][j][k] == Solid || m_geom[i][j][k] == Bound) 
                && m_geom[i][jpre][k] == Fluid)
              {
                m_geom[i][j][k] = Bound;
                m_normal[i][j][k][1] = -1;
              }
            else if ((m_geom[i][j][k] == Solid || m_geom[i][j][k] == Bound)
                     && m_geom[i][jnext][k] == Fluid)
              {
                m_geom[i][j][k] = Bound;
                m_normal[i][j][k][1] = 1;
              }

            if (m_lz != 1)
              {
                int knext  = (k + 1 + 2*m_lz)%m_lz;
                int kpre   = (k - 1 + 2*m_lz)%m_lz;
                  
                if ((m_geom[i][j][k] == Solid || m_geom[i][j][k] == Bound) 
                    && m_geom[i][j][kpre] == Fluid)
                  {
                    m_geom[i][j][k] = Bound;
                    m_normal[i][j][k][2] = -1;
                  }
                else if ((m_geom[i][j][k] == Solid || m_geom[i][j][k] == Bound)
                         && m_geom[i][j][knext] == Fluid)
                  {
                    m_geom[i][j][k] = Bound;
                    m_normal[i][j][k][2] = 1;
                  }
              }
          }

  
    //~ Finaly, we normalise normals ...
    for (int i = 0; i != m_lx; ++i) 
      for (int j = 0; j != m_ly; ++j) 
        for (int k = 0; k != m_lz; ++k) 
          {         
            double norm = 0.;
            if (m_lz == 1)
              {
                for (int l = 0; l != 2; ++l)
                  norm += std::pow(m_normal[i][j][0][l],2);
                for (int l = 0; l != 2; ++l)
                  m_normal[i][j][0][l] /= std::sqrt(norm);
              }
            else
              {
                for (int l = 0; l != 3; ++l)
                  norm += std::pow(m_normal[i][j][k][l],2);
                for (int l = 0; l != 3; ++l)
                  m_normal[i][j][k][l] /= std::sqrt(norm);
              }
          }
  }

  /// Load picture from file created with the png2txt script.
  void load (const char* inputFile) {
    std::stringstream fileName; fileName << inputFile;
    std::fstream in; in.open(fileName.str().c_str(), std::fstream::in);
    
    in >> m_lx  >> m_ly  >> m_lz;

    m_geom.assign(m_lx, m_ly, m_lz, Fluid);
    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});

    for (int k=0; k != m_lz; ++k) 
      for (int j=0; j != m_ly; ++j) 
        for (int i=0; i != m_lx; ++i) 
          {
            int value; in >> value;
            m_geom[i][j][k] = static_cast<node_type>(value);
          }

    in.close(); 
  }

  /// Save created geometry in file. This file is the input for simulation.
  void save (const char* outputFile) {
    std::stringstream fileName; fileName << outputFile;
    std::fstream out; out.open(fileName.str().c_str(), std::fstream::out);
    out.precision(std::numeric_limits<double>::digits);

    out << m_lx << " " << m_ly << " " << m_lz << "\n";

    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] != Bound)
            out << m_geom[i][j][k]      << "\n";
          else
            if (m_lz == 1) 
              out << m_geom[i][j][k]      << " " 
                  << m_normal[i][j][k][0] << " " 
                  << m_normal[i][j][k][1] << "\n";
            else
              out << m_geom[i][j][k]      << " " 
                  << m_normal[i][j][k][0] << " " 
                  << m_normal[i][j][k][1] << " " 
                  << m_normal[i][j][k][2] << "\n";

    out.close();
  }

  /// Save created geometry in file. 
  /// This file is formated for the gnuplot software and is only do for geometry checking.
  void save_with_coord (const char* outputFile) {
    std::stringstream fileName; fileName << outputFile;
    std::fstream out; out.open(fileName.str().c_str(), std::fstream::out);
    out.precision(std::numeric_limits<double>::digits);

    // index 0 : Fluid
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] == Fluid)
            if (m_lz == 1) 
              out << i  << " " 
                  << j  << "\n";
            else
              out << i << " " 
                  << j << " " 
                  << k << "\n";

    out << "\n\n";

    // index 1
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if ((m_geom[i][j][k] == Solid))
            if (m_lz == 1) 
              out << i  << " " 
                  << j  << "\n";
            else
              out << i << " " 
                  << j << " " 
                  << k << "\n";

    out << "\n\n";
   
    // index 2 : Bound
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] == Bound)
            if (m_lz == 1) 
              out << i  << " " 
                  << j  << "\n";
            else
              out << i << " " 
                  << j << " " 
                  << k << "\n"; 
    out << "\n\n";

    // index 3 : Normals
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] == Bound)
            if (m_lz == 1) 
              out << i                    << " " 
                  << j                    << " " 
                  << m_normal[i][j][k][0] << " " 
                  << m_normal[i][j][k][1] << "\n";
            else
              out << i << " " 
                  << j << " " 
                  << k << " " 
                  << m_normal[i][j][k][0] << " " 
                  << m_normal[i][j][k][1] << " " 
                  << m_normal[i][j][k][2] << "\n";
  
    out << "\n\n";

    out.close();
  }

  // ********************** Addons ******************** //

  /// Infos is:
  /// - Size of the geometry \f$ ( lx, ly, lz ) \f$.
  /// - The porosity \f$ \epsilon \f$ of the geometry, 
  ///   i.e. the ratio of the non-solid volume \f$ V_{fluid} \f$ (excluding boundary)
  ///   and the total volume (namely \f$ V_{total} = lx\,ly\,lz \f$). \n
  ///   Mathematicaly: \f$ \displaystyle \epsilon = \frac{V_{fluid}}{V_{total}}\f$
  /// \brief Provide informations about the geometry on the standard output.
  void infos () {
    std::cout << "Sizes = " 
              << m_lx << ", " << m_ly << ", " << m_lz 
              << "\n";
  
    int vol_fluid = 0;
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] == Fluid || m_geom[i][j][k] == Bound) ++vol_fluid;
  
    double SpX = 0;
    for (int i=1; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k) 
          if (m_geom[i][j][k] == Bound && m_normal[i][j][k][0] > 0) SpX += m_normal[i][j][k][0];

    double SpY = 0;
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k)  
          if (m_geom[i][j][k] == Bound && m_normal[i][j][k][1] > 0) SpY += m_normal[i][j][k][1];

    double SpZ = 0;
    for (int i=0; i != m_lx; ++i) 
      for (int j=0; j != m_ly; ++j) 
        for (int k=0; k != m_lz; ++k)  
          if (m_geom[i][j][k] == Bound && m_normal[i][j][k][2] > 0) SpZ += m_normal[i][j][k][2];

    std::cout << "Porosity = " 
              << (double)vol_fluid / (double)(m_lx * m_ly * m_lz) 
              << "\n";

    std::cout<< "Specific surface (X) = " 
             << (double)SpX / (double)(m_lx * m_ly * m_lz) 
             << "\n";
    
    std::cout << "Specific surface (Y) = " 
              << (double)SpY / (double)(m_lx * m_ly * m_lz) 
              << "\n";

    std::cout << "Specific surface (Z) = " 
              << (double)SpZ / (double)(m_lx * m_ly * m_lz) 
              << "\n";

    std::ofstream infos; 
    infos.precision(PRECISION);
    infos.open("geom_infos.txt", std::ofstream::app); 

    infos << "Sizes = " 
          << m_lx << ", " << m_ly << ", " << m_lz 
          << "\n";
    
    infos << "Porosity (V_fluid/V_total) = " 
          << (double)vol_fluid / (double)(m_lx * m_ly * m_lz) 
          << "\n";
    
    infos << "Specific surface (X) = " 
          << (double)SpX / (double)(m_lx * m_ly * m_lz) 
          << "\n";
    
    infos << "Specific surface (Y) = " 
          << (double)SpY / (double)(m_lx * m_ly * m_lz) 
          << "\n";

    infos << "Specific surface (Z) = " 
          << (double)SpZ / (double)(m_lx * m_ly * m_lz) 
          << "\n";
    infos.close();
  }

  size_t size (size_t axis) {
    switch (axis) {
    case 0:
      return m_lx;
      break; 
    case 1:
      return m_ly;
      break; 
    case 2:
      return m_lz;
      break;
    }
    return 0;
  }

  void box () { // 2D box

    for (size_t i = 0 ; i != m_lx; ++i)
      {
        m_geom[i][0][0] = Solid; 
        m_geom[i][m_ly-1][0] = Solid;  
      }
 
    for (size_t i = 0 ; i != m_ly; ++i)
      {
        m_geom[0][i][0] = Solid;
        m_geom[m_lx-1][i][0] = Solid; 
      }
  }
  void solidbox () { // 2D box

    for (size_t i = 0 ; i != m_lx; ++i)
      {
        m_geom[i][0][0] = Solid; 
        m_geom[i][m_ly-1][0] = Solid;  
        m_geom[i][1][0] = Solid; 
        m_geom[i][m_ly-2][0] = Solid;
      }
 
    for (size_t i = 0 ; i != m_ly; ++i)
      {
        m_geom[0][i][0] = Solid;
        m_geom[m_lx-1][i][0] = Solid; 
        m_geom[1][i][0] = Solid;
        m_geom[m_lx-2][i][0] = Solid;
      }
  }

  void box3d ()
  { 
    for (size_t i = 0 ; i != m_lx; ++i)
      for (size_t j = 0 ; j != m_ly; ++j)
        {
          m_geom[i][j][0] = Solid;
          m_geom[i][j][m_lz-1] = Solid;
        }
    
    for (size_t i = 0 ; i != m_lx; ++i)
      for (size_t j = 0 ; j != m_lz; ++j)
        {
          m_geom[i][0][j] = Solid;
          m_geom[i][m_ly-1][j] = Solid;
        }
 
    for (size_t i = 0 ; i != m_ly; ++i)
      for (size_t j = 0 ; j != m_lz; ++j)
        {
          m_geom[0][i][j] = Solid;
          m_geom[m_lx-1][i][j] = Solid;
        }
  }

  void disk (int cx, int cy, int radius) {
    for (int i = -radius; i != m_lx + radius; ++i) 
      for (int j = -radius; j != m_ly + radius; ++j) 
        {            
          int x = (i + 2*(int)m_lx)%(int)m_lx;
          int y = (j + 2*(int)m_ly)%(int)m_ly;
                                   
          if ((pow(i - cx,2) + pow(j - cy,2)) <= pow(radius+1,2))
            m_geom[x][y][0] = Solid;
        }
  }

  void sphere (int cx, int cy, int cz, int radius) {
    for (int i = -radius; i != m_lx + radius; ++i) 
      for (int j = -radius; j != m_ly + radius; ++j) 
        for (int k = -radius; k != m_lz + radius; ++k) 
          {            
            int x = (i + 2*(int)m_lx)%(int)m_lx;
            int y = (j + 2*(int)m_ly)%(int)m_ly;
            int z = (k + 2*(int)m_lz)%(int)m_lz;
                        
            if ((pow(i - cx,2) + pow(j - cy,2) + pow(k - cz,2)) <= pow(radius+1,2))
              m_geom[x][y][z] = Solid;
          }
  }

  void sphere_packing (int Nx, int Ny, int Nz, int radius, double rscale=1) {
    m_lx = 2*Nx*radius + 1;
    m_ly = 2*Ny*radius + 1;
    m_lz = 2*Nz*radius + 1;

    m_geom.assign(m_lx, m_ly, m_lz, Fluid);  
     
    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});
    

    for (int i = 0; i < Nx; ++i)
      {
        int cx = (2*i + 1)*radius;  
        for (int j = 0; j < Ny; ++j)
          {
            int cy = (2*j + 1)*radius;
            for (int k = 0; k < Nz; ++k)
              {
                int cz = (2*k + 1)*radius;
                sphere(cx,cy,cz,(int)(radius*rscale));
              }
          }
      }
  }

  void sphere_packing2 (int Nx, int Ny, int Nz, int radius, double rscale) {
    m_lx = 2*Nx*radius + 1;
    m_ly = 2*Ny*radius + 1;
    m_lz = 2*Nz*radius + 1;

    m_geom.assign(m_lx, m_ly, m_lz, Fluid);  
     
    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});
    

    for (int i = 0; i < Nx; ++i)
      {
        int cx = (2*i + 1)*radius;  
        for (int j = 0; j < Ny; ++j)
          {
            int cy = (2*j + 1)*radius;
            for (int k = 0; k < Nz; ++k)
              {
                int cz = (2*k + 1)*radius;
                sphere(cx,cy,cz,(int)(radius*rscale));
              }
          }
      }

    for (int i = 0; i < Nx-1; ++i)
      {
        int cx = (2*i + 2)*radius;  
        for (int j = 0; j < Ny-1; ++j)
          {
            int cy = (2*j + 2)*radius;
            for (int k = 0; k < Nz-1; ++k)
              {
                int cz = (2*k + 2)*radius;
                sphere(cx,cy,cz,(int)(radius*rscale/std::sqrt(2.)));
              }
          }
      }
  }

  void sphere_packing3 (int Nx, int Ny, int Nz, int radius, double rscale) {
    m_lx = 2*Nx*radius + 1;
    m_ly = 2*Ny*radius + 1;
    m_lz = 2*Nz*radius + 1;

    m_geom.assign(m_lx, m_ly, m_lz, Fluid);  
     
    m_normal.assign(m_lx, m_ly, m_lz, std::array<double, 3>{{0., 0., 0.}});
    

    for (int i = 0; i < Nx; ++i)
      {
        int cx = (2*i + 1)*radius;  
        for (int j = 0; j < Ny; ++j)
          {
            int cy = (2*j + 1)*radius;
            for (int k = 0; k < Nz; ++k)
              {
                int cz = (2*k + 1)*radius;
                sphere(cx,cy,cz,(int)(radius*rscale));
              }
          }
      }

    for (int i = 0; i < Nx; ++i)
      {
        int cx = (2*i + 2)*radius;  
        for (int j = 0; j < Ny; ++j)
          {
            int cy = (2*j + 2)*radius;
            for (int k = 0; k < Nz-1; ++k)
              {
                int cz = (2*k + 2)*radius;
                sphere(cx,cy,cz,(int)(radius*rscale/std::sqrt(2.)));
              }
          }
      }
  }

private:
  // Array3D provides deep copying, but no equality operator.
  bool same_geometry(const Array3D<node_type>& lhs,
                     const Array3D<node_type>& rhs) const {
    for (size_t i = 0; i < m_lx; ++i)
      for (size_t j = 0; j < m_ly; ++j)
        for (size_t k = 0; k < m_lz; ++k)
          if (lhs[i][j][k] != rhs[i][j][k]) return false;
    return true;
  }
  Array3D<node_type> m_geom, m_geom_tmp;
  /// Boundary normals'.
  Array3D<std::array<double, 3>> m_normal;
  /// 
  size_t m_lx, m_ly, m_lz;
};

#endif /* _GEOMETRY_H_ */
