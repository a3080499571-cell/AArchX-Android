/* Guest categories (__objc_catlist): a category's methods must be applied to
   the host class with class_replaceMethod (adding -extra: and +classExtra:,
   and overriding the class's own -base:), its protocols through
   class_addProtocol.  The host here is a small fake runtime recording those
   calls; host_check runs from the guest while the VM is live so the callback
   trampolines handed to class_replaceMethod can run the guest methods. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

#define MAX_CLASSES 16
#define MAX_METHODS 32
struct FakeClass { char name[64]; void *super; int registered; void *meta; };
static struct FakeClass g_classes[MAX_CLASSES];
static int g_nclasses;
struct FakeMethod { void *cls; void *sel; void *imp; char types[64]; int replaced; };
static struct FakeMethod g_methods[MAX_METHODS];
static int g_nmethods;
static char g_sel_store[32][64];
static int g_nsels;
static char g_ns_class_obj[64], g_ns_meta_obj[64], g_empty_cache[64];
static char g_meta_dummy[64];
static int g_proto_added;

static void *rt_sel_registerName(const char *name)
{
    if (!name) return NULL;
    for (int i = 0; i < g_nsels; i++)
        if (strcmp(g_sel_store[i], name) == 0) return g_sel_store[i];
    if (g_nsels >= 32) return NULL;
    snprintf(g_sel_store[g_nsels], 64, "%s", name);
    return g_sel_store[g_nsels++];
}

static void *rt_objc_allocateClassPair(void *super, const char *name, size_t extra)
{
    (void)extra;
    if (!name || g_nclasses >= MAX_CLASSES) return NULL;
    struct FakeClass *c = &g_classes[g_nclasses++];
    memset(c, 0, sizeof *c);
    snprintf(c->name, sizeof c->name, "%s", name);
    c->super = super;
    /* a metaclass object, distinct from the class */
    static char meta_store[8][64];
    c->meta = meta_store[g_nclasses - 1];
    printf("allocate class %s super=%p\n", c->name, super);
    return c;
}

static int rt_class_addMethod(void *cls, void *sel, void *imp, const char *types)
{
    if (g_nmethods >= MAX_METHODS) return 0;
    struct FakeMethod *m = &g_methods[g_nmethods++];
    m->cls = cls; m->sel = sel; m->imp = imp; m->replaced = 0;
    snprintf(m->types, sizeof m->types, "%s", types ? types : "");
    printf("add method cls=%p sel=%p imp=%p types=%s\n", cls, sel, imp, m->types);
    return 1;
}

static void *rt_class_replaceMethod(void *cls, void *sel, void *imp, const char *types)
{
    /* find the class's own entry of that name and replace its imp, else add */
    for (int i = 0; i < g_nmethods; i++)
        if (g_methods[i].cls == cls && g_methods[i].sel == sel) {
            g_methods[i].imp = imp;
            g_methods[i].replaced = 1;
            snprintf(g_methods[i].types, sizeof g_methods[i].types, "%s", types ? types : "");
            printf("replace method cls=%p sel=%p imp=%p types=%s\n", cls, sel, imp, types ? types : "");
            return g_methods[i].imp;
        }
    if (g_nmethods >= MAX_METHODS) return NULL;
    struct FakeMethod *m = &g_methods[g_nmethods++];
    m->cls = cls; m->sel = sel; m->imp = imp; m->replaced = 0;
    snprintf(m->types, sizeof m->types, "%s", types ? types : "");
    printf("replace method (new) cls=%p sel=%p imp=%p types=%s\n", cls, sel, imp, m->types);
    return imp;
}

static int rt_class_addProtocol(void *cls, void *proto)
{
    /* the host runtime reads the name from the protocol_t's word 1 */
    const char *pname = proto ? *(const char *const *)((const char *)proto + 8) : NULL;
    printf("add protocol cls=%p proto=%p name=%s\n", cls, proto, pname ? pname : "(null)");
    (void)cls; (void)proto;
    if (pname && strcmp(pname, "TagusProto") == 0)
        g_proto_added++;
    return 1;
}

static void rt_objc_registerClassPair(void *cls)
{
    for (int i = 0; i < g_nclasses; i++)
        if (&g_classes[i] == cls) g_classes[i].registered = 1;
}

static void *rt_object_getClass(void *o)
{
    if (o == (void *)g_meta_dummy) return g_meta_dummy;
    for (int i = 0; i < g_nclasses; i++)
        if (&g_classes[i] == o) return g_classes[i].meta;
    return g_meta_dummy;
}
static void *rt_class_getInstanceMethod(void *c, void *s) { (void)c; (void)s; return NULL; }
static const char *rt_method_getTypeEncoding(void *m) { (void)m; return ""; }

static struct FakeClass *find_class(const char *name)
{
    for (int i = 0; i < g_nclasses; i++)
        if (strcmp(g_classes[i].name, name) == 0) return &g_classes[i];
    return NULL;
}
static struct FakeMethod *find_method_cls(void *cls, const char *sel_name)
{
    void *sel = rt_sel_registerName(sel_name);
    for (int i = 0; i < g_nmethods; i++)
        if (g_methods[i].cls == cls && g_methods[i].sel == sel) return &g_methods[i];
    return NULL;
}

static long host_check(void)
{
    struct FakeClass *cat = find_class("TagusCat");
    if (!cat) { printf("no TagusCat\n"); return 1; }
    if (!cat->registered) return 2;
    struct FakeMethod *base = find_method_cls(cat, "base:");
    struct FakeMethod *extra = find_method_cls(cat, "extra:");
    struct FakeMethod *cextra = find_method_cls(cat->meta, "classExtra:");
    printf("methods base=%p(rep=%d) extra=%p cextra=%p proto_added=%d\n",
           (void*)base, base ? base->replaced : -1, (void*)extra, (void*)cextra, g_proto_added);
    if (!base || !base->replaced) return 3;         /* category overrode the class's own */
    if (!extra) return 4;                            /* category added */
    if (!cextra) return 5;                           /* class method on the metaclass */
    if (!g_proto_added) return 6;                    /* category protocol added */
    long (*call)(void *, void *, long) = (long (*)(void *, void *, long))extra->imp;
    long r = call(NULL, extra->sel, 7);
    printf("extra(7)=%ld want 17\n", r);
    if (r != 17) return 7;
    long (*callc)(void *, void *, long) = (long (*)(void *, void *, long))cextra->imp;
    long rc = callc(NULL, cextra->sel, 7);
    printf("classExtra(7)=%ld want 27\n", rc);
    if (rc != 27) return 8;
    long (*callb)(void *, void *, long) = (long (*)(void *, void *, long))base->imp;
    long rb = callb(NULL, base->sel, 7);
    printf("base(7)=%ld want 9 (category override)\n", rb);
    if (rb != 9) return 9;
    return 0;
}

int main(int argc, char **argv)
{
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_cat.so";
    const char *img = argc > 2 ? argv[2] : "/tmp/x86_objc_cat";
    setbuf(stdout, NULL);
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    setenv("OCERZ_TCACHE", "off", 1);
    setenv("OCERZ_IDENTITY", "1", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return 1; }
    int (*regn)(const char *, const void *, const char *) = dlsym(h, "ocerz_android_bridge_register_named");
    int (*regdat)(const char *, const void *) = dlsym(h, "ocerz_android_bridge_register_data");
    int (*run)(const char *, int, char **, char **) = dlsym(h, "ocerz_android_run");
    if (!regn || !regdat || !run) { printf("dlsym FAIL\n"); return 1; }
    regn("_object_getClass", (const void *)rt_object_getClass, "p(p)");
    regn("_class_getInstanceMethod", (const void *)rt_class_getInstanceMethod, "p(pp)");
    regn("_method_getTypeEncoding", (const void *)rt_method_getTypeEncoding, "p(p)");
    regn("_sel_registerName", (const void *)rt_sel_registerName, "p(p)");
    regn("_objc_allocateClassPair", (const void *)rt_objc_allocateClassPair, "p(ppL)");
    regn("_objc_registerClassPair", (const void *)rt_objc_registerClassPair, "v(p)");
    regn("_class_addMethod", (const void *)rt_class_addMethod, "b(pppp)");
    regn("_class_replaceMethod", (const void *)rt_class_replaceMethod, "p(pppp)");
    regn("_class_addProtocol", (const void *)rt_class_addProtocol, "b(pp)");
    regn("_host_check", (const void *)host_check, "l()");
    regdat("_OBJC_CLASS_$_NSObject", (const void *)g_ns_class_obj);
    regdat("_OBJC_METACLASS_$_NSObject", (const void *)g_ns_meta_obj);
    regdat("__objc_empty_cache", (const void *)g_empty_cache);
    char *av[] = { (char *)img, NULL };
    char *ev[] = { NULL };
    int rc = run(img, 1, av, ev);
    printf("[exit code %d] want 0\n", rc);
    return rc == 0 ? 0 : 1;
}
