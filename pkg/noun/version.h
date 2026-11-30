#ifndef U3_VERSION_H
#define U3_VERSION_H

/*  loom layout
 */
typedef c3_d       u3v_version;

#define U3V_VER1   (u3v_version)1  //  1.0
#define U3V_VER2   (u3v_version)2  //  2.0:    pointer compression
#define U3V_VER3   (u3v_version)3  //  3.0-rc: persistent memoization
#define U3V_VER4   (u3v_version)4  //  3.0:    bytecode alignment
#define U3V_VER5   (u3v_version)5  //  4.0:    palloc
#define U3V_VERLAT U3V_VER5

/*  bytecode semantics (within u3v_version)
 */
typedef c3_h       u3n_version;

#define U3N_VER1   (u3n_version)0  // zero-indexedfor backcompat
#define U3N_VER2   (u3n_version)1
#define U3N_VER_PATHS (u3n_version)4  // indexed dispatch and compiled projections
#define U3N_VER_PREFIX (u3n_version)5  // literal subject prefixes
#define U3N_VER_CELL (u3n_version)6  // checked cell projection
#define U3N_VER_EDITS (u3n_version)7  // paired field edits
#define U3N_VER_BIND (u3n_version)8  // split subject equality
#define U3N_VER_CASE (u3n_version)9  // direct tag dispatch
#define U3N_VER_ARGS (u3n_version)10  // calls with direct sample operands
#define U3N_VER_SAMPLE (u3n_version)11  // paired gate samples
#define U3N_VER_HINT (u3n_version)12  // quoted trace clues
#define U3N_VERLAT U3N_VER_HINT

/*  snapshot patch format
 */
typedef c3_h       u3e_version;

#define U3P_VER2   (u3e_version)2  //  top-level checksum added
#define U3P_VERLAT U3P_VER2

/*  top-level event log format
 */
#define U3D_VER1   1               //  <= 2.0
#define U3D_VER2   2               //  migration to 3.0 in-progress
#define U3D_VER3   3               //  3.0 (epoch system)
#define U3D_VERLAT U3D_VER3

/*  epoch layout
*/
#define U3E_VER1   1               //  north+south.bin
#define U3E_VER2   2               //  image.bin
#define U3E_VERLAT U3E_VER2

#endif /* ifndef U3_VERSION_H */
