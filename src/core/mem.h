#ifndef mem_h
#define mem_h

#define KB(x) ((usize)(x) * 1024ULL)
#define MB(x) (KB(x) * 1024ULL)
#define GB(x) (MB(x) * 1024ULL)

#define align_up(x, align)   (((x) + ((align) - 1)) & ~((align) - 1))
#define align_down(x, align) ((x) & ~((align) - 1))

#endif
