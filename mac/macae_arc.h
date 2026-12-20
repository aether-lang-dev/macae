/* macae_arc.h — memory management that compiles with ARC and without.
 *
 * A program's C compile takes every module's @cflags (Aether 0.1007.0), and
 * aether-ui's AppKit backend declares -fobjc-arc, so macae's .m files are
 * compiled with ARC whenever the program also imports `ui`, and without it
 * otherwise. These macros keep one source right in both: under ARC the
 * compiler owns retain/release, so they reduce to the value or to nothing. */
#ifndef MACAE_ARC_H
#define MACAE_ARC_H

#if __has_feature(objc_arc)
#define MACAE_RETAIN(x)        (x)
#define MACAE_RELEASE(x)       ((void)0)
#define MACAE_AUTORELEASE(x)   (x)
#define MACAE_SUPER_DEALLOC()  ((void)0)
#define MACAE_BRIDGE           __bridge
#else
#define MACAE_RETAIN(x)        [(x) retain]
#define MACAE_RELEASE(x)       [(x) release]
#define MACAE_AUTORELEASE(x)   [(x) autorelease]
#define MACAE_SUPER_DEALLOC()  [super dealloc]
#define MACAE_BRIDGE
#endif

/* GCD objects are Objective-C objects under ARC (OS_OBJECT_USE_OBJC), so
 * dispatch_release is unavailable there. */
#if __has_feature(objc_arc) && OS_OBJECT_USE_OBJC
#define MACAE_DISPATCH_RELEASE(x) ((void)0)
#else
#define MACAE_DISPATCH_RELEASE(x) dispatch_release(x)
#endif

#endif
