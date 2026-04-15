/*
 * Minimal X11/Xlib.h stub — just enough types for Vulkan Xlib surface.
 * The real libX11.so is resolved at runtime on the target rootfs.
 */
#ifndef _XLIB_H_
#define _XLIB_H_

typedef unsigned long XID;
typedef XID Window;
typedef XID VisualID;
typedef struct _XDisplay Display;
typedef int Bool;

#define True  1
#define False 0

#endif /* _XLIB_H_ */
