#ifndef MSTD_H_INCLUDE_GUARD
#define MSTD_H_INCLUDE_GUARD

// Umbrella include file for all the header files provided by the mstd

#include "mstd_algo.h"
#include "mstd_alloc.h"
#include "mstd_arr.h"
#include "mstd_bits.h"
#include "mstd_idlist.h"
#include "mstd_idlistq.h"
#include "mstd_ilist.h"
#include "mstd_islist.h"
#include "mstd_islistq.h"
#include "mstd_macro.h"
#include "mstd_span.h"
#include "mstd_strview.h"
#include "mstd_test.h"
#include "mstd_view.h"

#endif // MSTD_H_INCLUDE_GUARD

#ifdef MSTD_IMPL

#define MSTD_ALGO_IMPL
#include "mstd_algo.h"
#undef MSTD_ALGO_IMPL

#include "mstd_alloc.h"

#define MSTD_ARR_IMPL
#include "mstd_arr.h"
#undef MSTD_ARR_IMPL

#define MSTD_BITS_IMPL
#include "mstd_bits.h"
#undef MSTD_BITS_IMPL

#define MSTD_IDLIST_IMPL
#include "mstd_idlist.h"
#undef MSTD_IDLIST_IMPL

#define MSTD_IDLISTQ_IMPL
#include "mstd_idlistq.h"
#undef MSTD_IDLISTQ_IMPL

#define MSTD_ILIST_IMPL
#include "mstd_ilist.h"
#undef MSTD_ILIST_IMPL

#define MSTD_ISLIST_IMPL
#include "mstd_islist.h"
#undef MSTD_ISLIST_IMPL

#define MSTD_ISLISTQ_IMPL
#include "mstd_islistq.h"
#undef MSTD_ISLISTQ_IMPL

#include "mstd_macro.h"

#define MSTD_SPAN_IMPL
#include "mstd_span.h"
#undef MSTD_SPAN_IMPL

#define MSTD_STRVIEW_IMPL
#include "mstd_strview.h"
#undef MSTD_STRVIEW_IMPL

#define MSTD_TEST_IMPL
#include "mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_VIEW_IMPL
#include "mstd_view.h"
#undef MSTD_VIEW_IMPL

#endif // MSTD_IMPL
