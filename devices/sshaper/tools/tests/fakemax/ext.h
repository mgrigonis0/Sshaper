// A stand-in for the few Max calls sshaper_tilde.cpp makes, so that wrapper_test.cpp can run the wrapper itself without
// Max: time stands still until the test moves it, and what the outlets send goes to the test. Not used by any build.
#pragma once
#include <cstdlib>
#include <cstdio>
#include <functional>
#include <set>
#include <string>
#include <vector>

struct t_symbol { const char* s_name; };
struct t_class {};
struct t_object {};
struct t_pxobject { t_object ob; long z_misc; };
typedef long long t_atom_long;
enum { A_CANT = 1, A_LONG, A_FLOAT, A_GIMME, A_SYM, ASSIST_INLET, Z_NO_INPLACE = 1 };
typedef void* (*method)(void*, ...);
struct t_atom { int type = 0; double num = 0; t_symbol* sym = nullptr; };
#define CLASS_BOX 0

inline t_symbol* gensym(const char* s) {
    static std::set<std::string> names;
    static std::vector<t_symbol*> all;
    const std::string& n = *names.insert(s).first;
    for (t_symbol* t : all) if (n == t->s_name) return t;
    all.push_back(new t_symbol{n.c_str()});
    return all.back();
}
inline double atom_getfloat(const t_atom* a) { return a->num; }
inline t_atom_long atom_getlong(const t_atom* a) { return (t_atom_long)a->num; }
inline t_symbol* atom_getsym(const t_atom* a) { return a->sym; }
inline int atom_gettype(const t_atom* a) { return a->type; }
inline void atom_setfloat(t_atom* a, double v) { a->type = A_FLOAT; a->num = (float)v; }
inline void atom_setlong(t_atom* a, t_atom_long v) { a->type = A_LONG; a->num = (double)v; }
inline void atom_setsym(t_atom* a, t_symbol* s) { a->type = A_SYM; a->sym = s; }

namespace fake {
inline double now = 1e6;                                                             // ms
inline std::function<void(int, const std::string&, const std::vector<t_atom>&)> out;   // (which outlet, message, its items)
inline int outlets = 0;
}
inline double systime_ms() { return fake::now; }
inline void* outlet_new(void*, const char* type) { return type ? nullptr : (void*)(size_t)(100 + 6 - fake::outlets++ % 7); }   // (made right to left: 6 .. 0)
inline void outlet_anything(void* o, t_symbol* s, long n, t_atom* a) { if (fake::out) fake::out((int)((size_t)o - 100), s->s_name, std::vector<t_atom>(a, a + n)); }
inline void* clock_new(void*, method) { return nullptr; }
inline void clock_fdelay(void*, double) {}
inline void clock_unset(void*) {}
inline void* qelem_new(void*, method) { return nullptr; }
inline void qelem_set(void*) {}
inline void qelem_unset(void*) {}
inline void qelem_free(void*) {}
inline void object_free(void*) {}
inline void* object_alloc(t_class*);
inline t_class* class_new(const char*, method, method, long, long, int, int) { return new t_class(); }
inline void class_addmethod(t_class*, method, const char*, int, int) {}
inline void class_register(int, t_class*) {}
template <class... A> void object_method(A...) {}
template <class... A> void post(const char*, A...) {}
template <class... A> void object_warn(t_object*, const char* f, A... a) { std::printf("  (warning) "); std::printf(f, a...); std::printf("\n"); }
