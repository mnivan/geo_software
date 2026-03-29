/** @file gsLinearAlgebra.h

    @brief This is the main header file that collects wrappers of Eigen for linear algebra.

    This file is part of the G+Smo library. 

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.
    
    Author(s): A. Mantzaflaris
*/


# pragma once

#include <gsCore/gsMath.h>

// Eigen linear algebra library (http://eigen.tuxfamily.org)

// Make Eigen use GISMO_ASSERT which throws exceptions
//
// Must be defined before including Eigen headers
// http://eigen.tuxfamily.org/dox-3.2/TopicPreprocessorDirectives.html
#define eigen_assert( cond ) GISMO_ASSERT( cond, "" )

// Plugin provides extra members
#define EIGEN_MATRIXBASE_PLUGIN <gsMatrix/gsMatrixAddons.h>
#define EIGEN_PLAINOBJECTBASE_PLUGIN <gsMatrix/gsPlainObjectBaseAddons.h>

#ifdef GISMO_USE_SYSTEM_EIGEN

// Use system-installed Eigen; create gsEigen as a namespace alias
#include <gsMatrix/gsEigenDeclarations.h>

#include <Eigen/Core>

#if defined(gsMpfr_ENABLED)
#include <unsupported/Eigen/MPRealSupport>
#endif

#if defined(gsGmp_ENABLED)
#include <unsupported/Eigen/MPQClassSupport>
#endif

#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <Eigen/StdVector>
#include <Eigen/Geometry>

// Extra Eigen code
#include <gsMatrix/Adjugate.h>
#include <gsMatrix/BlockDiag.h>
#include <gsMatrix/BlockTranspose.h>

#ifdef GISMO_WITH_SUPERLU
#include <Eigen/SuperLUSupport>
#endif

#ifdef GISMO_WITH_PARDISO
#include <Eigen/PardisoSupport>
#endif

#ifdef GISMO_WITH_PASTIX
#include <Eigen/PaStiXSupport>
#endif

#ifdef GISMO_WITH_PYBIND11
#include <pybind11/eigen.h>
#endif

namespace gsEigen = Eigen;

// When using system Eigen, gsEigen is an alias; reopening it requires the real name
#define GISMO_EIGEN_OPEN_NAMESPACE namespace Eigen {
#define GISMO_EIGEN_CLOSE_NAMESPACE }

#undef eigen_assert
#undef EIGEN_MATRIXBASE_PLUGIN
#undef EIGEN_PLAINOBJECTBASE_PLUGIN

#else // Use bundled Eigen (renamed to gsEigen namespace)

#define Eigen gsEigen
#include <gsMatrix/gsEigenDeclarations.h>

#include <gsEigen/Core>

#if defined(gsMpfr_ENABLED)
#include <unsupported/Eigen/MPRealSupport>
#endif

#if defined(gsGmp_ENABLED)
#include <unsupported/Eigen/MPQClassSupport>
#endif

#include <gsEigen/Dense>
#include <gsEigen/Sparse>
#include <gsEigen/StdVector>
#include <gsEigen/Geometry>

// Extra Eigen code
#include <gsMatrix/Adjugate.h>
#include <gsMatrix/BlockDiag.h>
#include <gsMatrix/BlockTranspose.h>

#ifdef GISMO_WITH_SUPERLU
#include <gsEigen/SuperLUSupport>
#endif

#ifdef GISMO_WITH_PARDISO
#include <gsEigen/PardisoSupport>
#endif

#ifdef GISMO_WITH_PASTIX
#include <gsEigen/PaStiXSupport>
#endif

// sparsesuite
//#include <gsEigen/UmfPackSupport>
//#include <gsEigen/SPQRSupport>
//#include <gsEigen/CholmodSupport>

// METIS
//#include <gsEigen/MetisSupport>

// PaStiX
//#include <gsEigen/PaStiXSupport>

#ifdef GISMO_WITH_PYBIND11
#include <pybind11/eigen.h>
#endif

#undef Eigen
#undef eigen_assert
#undef EIGEN_MATRIXBASE_PLUGIN
#undef EIGEN_PLAINOBJECTBASE_PLUGIN

// When using bundled Eigen, gsEigen IS the real namespace
#define GISMO_EIGEN_OPEN_NAMESPACE namespace gsEigen {
#define GISMO_EIGEN_CLOSE_NAMESPACE }

#endif // GISMO_USE_SYSTEM_EIGEN


namespace gismo
{

using gsEigen::internal::cast; // from Core/MathFunctions.h

#ifdef GISMO_USE_SYSTEM_EIGEN
/**
 * @brief Extended IncompleteLUT that exposes factors and permutations.
 *
 * The bundled Eigen copy has custom G+Smo extensions (factors(),
 * fillReducingPermutation(), inversePermutation()). When using system
 * Eigen these are not available, so we provide them via inheritance.
 */
template<typename Scalar, typename StorageIndex = int>
class gsIncompleteLUT
    : public gsEigen::IncompleteLUT<Scalar, StorageIndex>
{
    typedef gsEigen::IncompleteLUT<Scalar, StorageIndex> Base;
public:
    using Base::Base;

    const typename Base::FactorType factors() const
    { return this->m_lu; }

    const gsEigen::PermutationMatrix<gsEigen::Dynamic,gsEigen::Dynamic,StorageIndex>
    fillReducingPermutation() const
    { return this->m_P; }

    const gsEigen::PermutationMatrix<gsEigen::Dynamic,gsEigen::Dynamic,StorageIndex>
    inversePermutation() const
    { return this->m_Pinv; }
};
#endif

/**
   \brief Check if all the entires if the matrix \a x are not NAN (not
   a number)

   See https://en.wikipedia.org/wiki/Floating_point#Special_values
   and https://en.wikipedia.org/wiki/NaN
 */
template<typename Derived>
inline bool (isnumber)(const gsEigen::MatrixBase<Derived>& x)
{ return ((x.array() == x.array())).all(); }

/**
   \brief Check if all the entires if the matrix \a x are not INF (infinite)

   See https://en.wikipedia.org/wiki/Floating_point#Special_values
 */
template<typename Derived>
inline bool isfinite(const gsEigen::MatrixBase<Derived>& x)
{ return ( (x - x).array() == (x - x).array()).all(); }



//Constantss related to gsMatrix
//( see also external/Eigen/src/Core/util/Constants.h )
using gsEigen::Dynamic ;//=-1

using gsEigen::Lower;//=1
using gsEigen::Upper;//=2

// Values for matrix align options
using gsEigen::RowMajor;//=0
using gsEigen::ColMajor;//=1
using gsEigen::AutoAlign;//=0

template<class T, int _Rows, int _Cols> class gsAsMatrix ;
template<class T, int _Rows, int _Cols> class gsAsConstMatrix ;

template<class T, int _Rows> class gsAsVector ;
template<class T, int _Rows> class gsAsConstVector ;

// helper template for changing the dimension of a matrix
template <int Dim, int Change>
struct ChangeDim
{
    enum { D = Change+Dim<0 ? 0 : Dim + Change };
};
template <int Change>
struct ChangeDim<Dynamic, Change>
{
    enum { D = Dynamic };
};


/**
   @brief Adaptor for Eigen types
*/
template<typename T>
struct gsEigenAdaptor
{
public:
    // Note: IncompleteILU is not compatible with
    // gsEigen::ConjugateGradient because this preconditionner does not
    // preserve symmetry.

    /// Congugate gradient without preconditioner (identity as preconditioner) 
    typedef gsEigen::ConjugateGradient<gsEigen::SparseMatrix<T,0,index_t>,
            gsEigen::Lower|gsEigen::Upper, gsEigen::IdentityPreconditioner> CGIdentity;

    /// Congugate gradient with diagonal (Jacobi) preconditioner
    typedef gsEigen::ConjugateGradient<gsEigen::SparseMatrix<T,0,index_t>, 
            gsEigen::Lower|gsEigen::Upper, gsEigen::DiagonalPreconditioner<T> > CGDiagonal;

    /// BiCGSTAB with Incomplete LU factorization with dual-threshold strategy
    typedef gsEigen::BiCGSTAB<gsEigen::SparseMatrix<T,0,index_t>,
                            gsEigen::IncompleteLUT<T, index_t> > BiCGSTABILUT;

    /// BiCGSTAB with Diagonal (Jacobi) preconditioner
    typedef gsEigen::BiCGSTAB<gsEigen::SparseMatrix<T,0,index_t>,
                            gsEigen::DiagonalPreconditioner<T> > BiCGSTABDiagonal;

    /// BiCGSTAB without preconditioner (identity as preconditioner) 
    typedef gsEigen::BiCGSTAB<gsEigen::SparseMatrix<T,0,index_t>,
                            gsEigen::IdentityPreconditioner > BiCGSTABIdentity;

    /// Direct LDLt factorization
    typedef gsEigen::SimplicialLDLT<gsEigen::SparseMatrix<T,0,index_t> > SimplicialLDLT;

    /// Direct LLt factorization
    typedef gsEigen::SimplicialLLT<gsEigen::SparseMatrix<T,0,index_t> > SimplicialLLT;

    /// Sparse LU solver
    typedef gsEigen::SparseLU<gsEigen::SparseMatrix<T,0,index_t>,
                            gsEigen::COLAMDOrdering<index_t> > SparseLU;

    /// Sparse QR solver
    typedef gsEigen::SparseQR<gsEigen::SparseMatrix<T,0,index_t>,
                            gsEigen::COLAMDOrdering<index_t> > SparseQR;
    
    #ifdef GISMO_WITH_SUPERLU
    /// SuperLU (if enabled)
    typedef gsEigen::SuperLU<gsEigen::SparseMatrix<T,0,index_t> > SuperLU;
    #endif

    #ifdef GISMO_WITH_PARDISO
    /// Pardiso (if enabled)
    typedef gsEigen::PardisoLDLT<gsEigen::SparseMatrix<T,0,int> > PardisoLDLT;
    typedef gsEigen::PardisoLLT <gsEigen::SparseMatrix<T,0,int> > PardisoLLT;
    typedef gsEigen::PardisoLU  <gsEigen::SparseMatrix<T,0,int> > PardisoLU;
    #endif

};

} // namespace gismo


#include <gsMatrix/gsMatrixBlockView.h>
#include <gsMatrix/gsMatrix.h>
#include <gsMatrix/gsVector.h>
#include <gsMatrix/gsAsMatrix.h>
#include <gsMatrix/gsSparseMatrix.h>
#include <gsMatrix/gsSparseVector.h>
#include <gsMatrix/gsSparseSolver.h>
#include <gsMatrix/gsPoint.h>
