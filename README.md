# maBLB

**maBLB** (*many Beams Lattice Boltzmann*) est une bibliothèque C++ d'en-têtes
seuls qui résout l'équation de Boltzmann-BGK par la méthode de Boltzmann sur
réseau (LBM), avec des espaces de vitesses à **beaucoup de vitesses discrètes**.
Elle sert à simuler des écoulements dans des géométries complexes :

- sur une large plage de nombres de Knudsen (0⁺ ≤ Kn ≤ 10), donc du régime
  continu jusqu'au régime raréfié ;
- à faible nombre de Mach (Ma < 0,1), là où la compressibilité est négligeable.

Les espaces de vitesses sont construits par quadrature de Gauss-Hermite, et on
peut combiner plusieurs ordres de quadrature, par exemple H3 + H4.

## Structure du dépôt

```
include/              Bibliothèque (en-têtes seuls)
  maBLB.hpp           En-tête principal : inclut globals, lattice, vspace
  globals.hpp         Types, enum node_type {Solid, Fluid, Bound}, macros DEBUG
  lattice.hpp         Lattice<D, N> : réseau, propagation, collision, macros
  node.hpp            Fluid_Node / Bound_Node : distributions et équilibre BGK
  vspace.hpp          Vspace<D, N> : espace de vitesses lu depuis un fichier
  quad.hpp            Quad1D/2D/3D<ordre> : quadratures de Gauss-Hermite
  geometry.hpp        Geom : construction, sauvegarde et analyse de géométries
  array.hpp, sarray.hpp  Tableaux 1D/2D/3D génériques et symétriques
simulations/
  canal_carre/        Exemple de simulation (main.cpp + Makefile)
SConstruct            Script de compilation SCons appelé par les Makefile
Doxyfile              Configuration Doxygen (sortie dans doc/)
```

## Prérequis

- un compilateur C++11 (g++ ≥ 4.7, clang, ou MinGW-w64 sous Windows) ;
- pour la compilation « officielle » : `make` et [SCons](https://scons.org/) ;
- pour le mode parallèle : `mpicxx` (option `parallel`, encore expérimentale) ;
- pour la documentation : Doxygen (facultatif).

## Compiler et lancer l'exemple

### Avec Make + SCons (Linux / macOS)

Le `Makefile` de chaque simulation contient seulement des options ; il les
transmet à `SConstruct`.

```sh
cd simulations/canal_carre
make            # compile main.cpp → exécutable ./main
./main
make clean
```

Les options se règlent en tête du `Makefile` : `optimize`, `debug` (active
`-DDEBUG` et donc les `ASSERT`/`THROW`), `profile`, `parallel`, compilateurs et
flags. Le chemin de SCons est fixé à `/usr/bin/scons`, à adapter si besoin.

### Directement avec g++ (y compris Windows / MSYS2)

La bibliothèque n'est faite que d'en-têtes : un seul appel au compilateur
suffit.

```sh
g++ -std=c++11 -O2 -Iinclude simulations/canal_carre/main.cpp -o build/canal_carre
```

Lancez ensuite l'exécutable **depuis un dossier de travail dédié**, car il
écrit tous ses fichiers dans le répertoire courant :

```sh
mkdir -p build/run && cd build/run
../canal_carre
```

> Sous Windows, ajoutez `C:\msys64\ucrt64\bin` au `PATH` (pour les DLL MinGW).
> Au démarrage, le programme appelle `rm -f` pour nettoyer les anciens
> résultats ; il faut donc que `rm` soit disponible (MSYS2 / Git Bash).
> Sinon, l'appel échoue sans gravité.

## Écrire une simulation

Une simulation suit toujours le même schéma (voir
[`simulations/canal_carre/main.cpp`](simulations/canal_carre/main.cpp)) :

```cpp
#include "maBLB.hpp"
#include "geometry.hpp"
#include "quad.hpp"

const size_t TD = 2;   // dimension
const size_t TN = 25;  // nombre de vitesses discrètes

int main() {
  // 1. Géométrie : Solid / Fluid, puis détection des nœuds de bord
  Geom G(Lx, Ly, 1);
  G.set_node_type(x, y, 0, Solid);   // ...
  G.box();
  G.creat_boundary();
  G.save("in_geom.txt");

  // 2. Espace de vitesses : Quad2D<ordre>, écrit dans vspace.txt
  //    (voir Create_velocity_space() dans l'exemple)

  // 3. Réseau
  Lattice<TD, TN> L;
  L.load_geometry("in_geom.txt");
  L.load_velocity_space("vspace.txt");

  // 4. Initialisation : omega0, rho, u, theta, puis f = f_eq
  //    L.set_omega0(...), L.set_rho(...), L.set_u(...), L.set_f2feq(...)

  // 5. Boucle en temps
  while (!converged) {
    // conditions aux limites (ex. pression : set_fInPrX / set_fOutPrX)
    L.propagate_and_collide();
    // L.compute_macros(iX, iY, iZ); puis L.rho(), L.u(), L.theta()...
  }
}
```

`TN` doit correspondre au nombre de vitesses écrites dans `vspace.txt`. Par
exemple, Quad2D<3> + Quad2D<4> donne 9 + 16 = 25 vitesses.

## L'exemple `canal_carre`

Malgré son nom, la version actuelle simule un **sifflet en coupe longitudinale
2D** sur une grille de 500 × 30 :

- un conduit étroit amène le jet vers un biseau ;
- une cavité résonante est fermée en bout ;
- l'écoulement est piloté par un gradient de pression entre l'entrée
  (ρ = 7) et la sortie (ρ = 1).

Le réseau utilise D2Q25 (H3 + H4), avec Kn = 1 et Ma = 0,001.
La boucle s'arrête quand la variation de Σ|uₓ| entre deux pas devient
inférieure à 1e-8.

### Fichiers produits

| Fichier | Contenu |
|---|---|
| `in_geom.txt`, `coord_geom.txt` | Géométrie (types de nœuds, avec ou sans coordonnées) |
| `geom_infos.txt` | Tailles, porosité, surfaces spécifiques |
| `vspace.txt` | Espace de vitesses : c0 puis (cx, cy, w) pour chaque vitesse |
| `sim.res` | Champs complets tous les `save_step` pas : ρ, ρ − ρ_lin, uₓ/u_max, u_y/u_max, ‖u‖/u_max, θ/θ0, p/p0 |
| `u_vec.res` | Champ de vitesse (x, y, uₓ, u_y), pour un tracé vectoriel |
| `profils.res` | Profils transverses en sortie (x = Lx − 1) |
| `profilsX.res` | Profils longitudinaux sur l'axe (y = Ly/2) |
| `results` | Kn, débit adimensionné Q, vitesse de glissement à la paroi |

Les fichiers `.res` sont au format blocs séparés par des lignes vides, prêts
pour gnuplot (`index`).

> ⚠️ `sim.res` et `u_vec.res` sont réécrits en ajout tous les 10 pas et
> grossissent vite : plus de 100 Mo par minute sur cet exemple. Augmentez
> `save_step` pour de longs calculs. Tous les `*.res` sont exclus du dépôt
> par le `.gitignore`.

## Documentation

```sh
doxygen Doxyfile     # génère doc/html/index.html
```

## Auteur

Léonard de Izarra
