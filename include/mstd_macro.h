#ifndef MSTD_MACRO_H_INCLUDED
#define MSTD_MACRO_H_INCLUDED

#define MSTD_MACRO_CAT_INTERNAL(l, r) l##r
#define MSTD_MACRO_CAT(l, r) MSTD_MACRO_CAT_INTERNAL (l, r)

#define MSTD_MACRO_VAR(name)                                                  \
    MSTD_MACRO_CAT (mstd_macro_var________, MSTD_MACRO_CAT (name, __LINE__))

#define MSTD_MACRO_SCOPE(initializer, finalizer)                              \
    for (int MSTD_MACRO_VAR (i) = (initializer, 0); MSTD_MACRO_VAR (i) != 1;  \
         MSTD_MACRO_VAR (i) = (finalizer, 1))

#define MSTD_MACRO_SCOPE_INIT_ONLY(initializer)                               \
    for (int MSTD_MACRO_VAR (i) = (initializer, 0); MSTD_MACRO_VAR (i) != 1;  \
         MSTD_MACRO_VAR (i) = 1)

#define MSTD_MACRO_SCOPE_FIN_ONLY(finalizer)                                  \
    for (int MSTD_MACRO_VAR (i) = 0; MSTD_MACRO_VAR (i) != 1;                 \
         MSTD_MACRO_VAR (i) = (finalizer, 1))

#define MSTD_MACRO_SCOPE_FINALIZE() continue

#define MSTD_MACRO_UNUSED_VAR(v) (void)(v)

#define MSTD_MACRO_ARR_LEN(arr) (sizeof ((arr)) / sizeof ((arr)[0]))

#define MSTD_MACRO_CAST_FIELD_PTR_TO_STRUCT_PTR(field_ptr, struct_t,          \
                                                field_name)                   \
    ((struct_t) *)((void *)((char *)(field_ptr)                               \
                            - offsetof ((struct_t), (field_name))))

#define MSTD_MACRO_CAST_CONST_FIELD_PTR_TO_CONST_STRUCT_PTR(                  \
    field_ptr, struct_t, field_name)                                          \
    (const (struct_t) *)((                                                    \
        const void *)((const char *)(field_ptr)                               \
                      - offsetof ((struct_t), (field_name))))

#endif
