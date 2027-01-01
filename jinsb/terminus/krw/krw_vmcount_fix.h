//  Xcode 26.6 (iPhoneOS 26.5 SDK) me HOST_VM_INFO64_COUNT sirf 62 words hai,
//  jabke iOS 27 kernel (24A446 / 24B156) 104 (0x68) words bhejta hai.
//  jinsb/terminus ye 0x68 par likha gaya hai (upstream _Static_assert 0x68).
//  Agar SDK ka constant chhota ho to use 0x68 par pin kar do.
#ifndef KRW_VM64_COUNT
#define KRW_VM64_COUNT 0x68u
#endif
#if HOST_VM_INFO64_COUNT != KRW_VM64_COUNT
#undef HOST_VM_INFO64_COUNT
#define HOST_VM_INFO64_COUNT ((mach_msg_type_number_t)KRW_VM64_COUNT)
#endif
