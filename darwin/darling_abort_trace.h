#ifndef _DARLING_ABORT_TRACE_H
#define _DARLING_ABORT_TRACE_H

// libsystem_kernel prints the call chain of the caller when the guest runs with DARLING_ABORT_TRACE=1 and does
// nothing otherwise. The symbol is referenced weakly so that this library still loads next to a libsystem_kernel
// that predates it. `what` names the path that is about to raise a fatal signal, `detail` is its message or NULL.
extern void darling_abort_trace(const char *what, const char *detail) __attribute__((weak_import));

#define DARLING_ABORT_TRACE(what, detail) \
	do { \
		if (darling_abort_trace) \
			darling_abort_trace((what), (detail)); \
	} while (0)

#endif /* _DARLING_ABORT_TRACE_H */
