/* Dreamcast PowerVR BRender driver (KallistiOS PVR API). */
#ifndef _BRDCREND_H_
#define _BRDCREND_H_

#ifndef _BRENDER_H_
#error Please include brender.h first
#endif

/* Device entry point; the device identifier is "DCPVR". */
struct br_device* BrDrv1DCBegin(const char* arguments);

#endif /* _BRDCREND_H_ */
