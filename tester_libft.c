
/* ************************************************************************** */
/*                        LIBFT TESTER  V0.1                                  */
/* ************************************************************************** */

/* Usage:
 * 1 - Norminette check and make libft
 * 2 - Make again to check if it relinks
 * 3 - Copy test file into libft folder
 * 4 - Compile: cc -Wall -Werror -Wextra tester_libft.c libft.a
 * 5 - run with sanitizer: cc -fsanitize=address tester_libft.c libft.a
 *      then ./a.out
 * 6 - run with valgrind to check for leaks: valgrind --leak-check=full ./a.out
 */

#include "libft.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <setjmp.h>
#include <fcntl.h>
#include <stdint.h>

/* ================= GLOBAL ================= */
int g_passed = 0;
int g_failed = 0;

static void list_del(void *content)
{
    (void)content;
}

static void free_split(char **split)
{
    size_t i;

    if (!split)
        return;
    i = 0;
    while (split[i])
    {
        free(split[i]);
        i++;
    }
    free(split);
}

static char *read_fd_output(int fd)
{
    char buffer[256];
    char *result;
    ssize_t bytes_read;
    size_t total;

    result = calloc(1, 1);
    if (!result)
        return (NULL);
    total = 0;
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0)
    {
        char *new_result = malloc(total + (size_t)bytes_read + 1);

        if (!new_result)
        {
            free(result);
            return (NULL);
        }
        memcpy(new_result, result, total);
        memcpy(new_result + total, buffer, (size_t)bytes_read);
        new_result[total + (size_t)bytes_read] = '\0';
        free(result);
        result = new_result;
        total += (size_t)bytes_read;
    }
    return (result);
}

static int string_equals(const char *expected, const char *got)
{
    if (expected == NULL && got == NULL)
        return (1);
    if (expected == NULL || got == NULL)
        return (0);
    return (strcmp(expected, got) == 0);
}

/* ================= SEGFAULT PROTECTION ================= */
static jmp_buf g_jmp;

void segv_handler(int sig)
{
    (void)sig;
    longjmp(g_jmp, 1);
}

#define TEST_NO_CRASH(name, code) \
    do { \
        signal(SIGSEGV, segv_handler); \
        if (setjmp(g_jmp) == 0) { \
            code; \
            printf("✅ %s\n", name); g_passed++; \
        } else { \
            printf("❌ %s (segfault)\n", name); g_failed++; \
        } \
    } while (0)

/* ================= BASIC MACROS ================= */
#define TEST_INT(name, e, g) \
    do { if ((long long)(e) == (long long)(g)) { printf("✅ %s\n", name); g_passed++; } \
    else { printf("❌ %s (%lld vs %lld)\n", name, (long long)(e), (long long)(g)); g_failed++; }} while(0)

#define TEST_STR(name, e, g) \
    do { const char *test_expected = (e); const char *test_got = (g); \
    if (string_equals(test_expected, test_got)) \
    { printf("✅ %s\n", name); g_passed++; } \
    else { printf("❌ %s\n", name); g_failed++; }} while(0)

#define TEST_OP(name, cond) \
    do { if (cond) { printf("✅ %s\n", name); g_passed++; } \
    else { printf("❌ %s\n", name); g_failed++; }} while(0)

/* ================= PART 1 ================= */

void test_char_types(void)
{
    TEST_INT("isalpha", 1, ft_isalpha('A'));
    TEST_INT("isdigit", 1, ft_isdigit('5'));
    TEST_INT("isalnum", 1, ft_isalnum('a'));
    TEST_INT("isascii", 0, ft_isascii(200));
    TEST_INT("isprint", 0, ft_isprint('\n'));
    TEST_INT("isalpha lower", 1, ft_isalpha('z'));
    TEST_INT("isdigit zero", 1, ft_isdigit('0'));
}

void test_case(void)
{
    TEST_INT("toupper", 'A', ft_toupper('a'));
    TEST_INT("tolower", 'z', ft_tolower('Z'));
    TEST_INT("toupper already upper", 'A', ft_toupper('A'));
    TEST_INT("tolower already lower", 'a', ft_tolower('a'));
}

void test_memory(void)
{
    char a[10], b[10];
    memset(a, 'A', 10);
    ft_memset(b, 'A', 10);
    TEST_OP("memset", memcmp(a,b,10)==0);

    ft_bzero(b,5);
    TEST_OP("bzero", b[0]==0 && b[4]==0 && b[5]=='A');

    char src[]="Hello";
    char dst[10];
    ft_memcpy(dst,src,5);
    TEST_OP("memcpy", memcmp(dst,src,5)==0);

    char m[]="abcdef";
    ft_memmove(m+2,m,4);
    TEST_STR("memmove overlap", "ababcd", m);

    char n[]="abcdef";
    ft_memmove(n, n+2, 4);
    TEST_STR("memmove reverse overlap", "cdefef", n);

    char z[] = "xyz";
    TEST_OP("memmove zero length", ft_memmove(z, z + 1, 0) == z);

    TEST_OP("memcmp zero length", ft_memcmp("abc", "xyz", 0) == 0);
}

void test_strings(void)
{
    TEST_INT("strlen", 5, ft_strlen("Hello"));
    TEST_INT("strlen empty", 0, ft_strlen(""));

    char d[10];
    TEST_INT("strlcpy ret", 5, ft_strlcpy(d,"Hello",10));
    TEST_STR("strlcpy", "Hello", d);

    char d3[4];
    TEST_INT("strlcpy trunc ret", 5, ft_strlcpy(d3,"Hello",sizeof(d3)));
    TEST_STR("strlcpy trunc", "Hel", d3);

    char d5[1] = { 'X' };
    TEST_INT("strlcpy zero size ret", 5, ft_strlcpy(d5, "Hello", 0));
    TEST_OP("strlcpy zero size unchanged", d5[0] == 'X');

    char d2[10]="Hi";
    TEST_INT("strlcat ret", 3, ft_strlcat(d2,"!",10));
    TEST_STR("strlcat", "Hi!", d2);

    char d4[4] = "Hi";
    TEST_INT("strlcat trunc ret", 7, ft_strlcat(d4,"World",sizeof(d4)));
    TEST_STR("strlcat trunc", "HiW", d4);

    char d6[4] = "Hi";
    TEST_INT("strlcat zero size ret", 2, ft_strlcat(d6, "World", 0));
    TEST_STR("strlcat zero size unchanged", "Hi", d6);

    TEST_OP("strncmp <", ft_strncmp("abc","abd",3)<0);
    TEST_OP("memcmp >", ft_memcmp("abd","abc",3)>0);
    TEST_INT("strncmp equal", 0, ft_strncmp("abc","abc",3));
    TEST_INT("strncmp zero", 0, ft_strncmp("abc","xyz",0));

    TEST_OP("strchr", ft_strchr("abc",'b')!=NULL);
    TEST_OP("strrchr", ft_strrchr("aba",'a')!=NULL);
    TEST_OP("strchr nul terminator", ft_strchr("abc",'\0') != NULL);
    TEST_OP("strrchr nul terminator", ft_strrchr("abc",'\0') != NULL);

    TEST_OP("memchr", ft_memchr("abc",'b',3)!=NULL);
    TEST_OP("memchr missing", ft_memchr("abc",'z',3)==NULL);
    TEST_OP("memchr zero length", ft_memchr("abc",'a',0)==NULL);

    TEST_STR("strnstr", "World",
        ft_strnstr("Hello World","World",11));
    TEST_OP("strnstr missing", ft_strnstr("Hello World","xyz",11)==NULL);
    TEST_STR("strnstr empty needle", "Hello World",
        ft_strnstr("Hello World", "", 11));
}

void test_alloc(void)
{
    char *s = ft_strdup("Hello");
    TEST_STR("strdup", "Hello", s);
    free(s);

    int *c = ft_calloc(5,sizeof(int));
    TEST_OP("calloc zero", c && c[0]==0 && c[4]==0);
    free(c);

    TEST_NO_CRASH("calloc size 0", {
        c = ft_calloc(0, sizeof(int));
        free(c);
    });

    TEST_OP("calloc overflow", ft_calloc(SIZE_MAX / 2 + 1, 2) == NULL);
}

void test_atoi(void)
{
    TEST_INT("atoi", 42, ft_atoi("42"));
    TEST_INT("atoi weird", -12, ft_atoi("   -0012a42"));
}

/* ================= PART 2 ================= */

void test_part2(void)
{
    char *s;

    s = ft_substr("Hello",1,3);
    TEST_STR("substr", "ell", s);
    free(s);

    s = ft_substr("Hello",10,3);
    TEST_STR("substr out of range", "", s);
    free(s);

    s = ft_strjoin("Hi","!");
    TEST_STR("strjoin", "Hi!", s);
    free(s);

    s = ft_strjoin("", "Hi");
    TEST_STR("strjoin empty", "Hi", s);
    free(s);

    s = ft_strtrim("xxxHi!xxx","x");
    TEST_STR("strtrim", "Hi!", s);
    free(s);

    s = ft_strtrim("", "x");
    TEST_STR("strtrim empty", "", s);
    free(s);

    s = ft_strtrim("xxxxx", "x");
    TEST_STR("strtrim all trimmed", "", s);
    free(s);

    char **sp = ft_split("a b c",' ');
    TEST_OP("split", sp != NULL);
    if (sp)
    {
        TEST_STR("split", "a", sp[0]);
        TEST_STR("split", "b", sp[1]);
        TEST_STR("split", "c", sp[2]);
    }
    free_split(sp);

    sp = ft_split("  a  b   c  ", ' ');
    TEST_OP("split trim spaces", sp != NULL);
    if (sp)
    {
        TEST_STR("split trim spaces", "a", sp[0]);
        TEST_STR("split trim spaces", "b", sp[1]);
        TEST_STR("split trim spaces", "c", sp[2]);
    }
    free_split(sp);

    sp = ft_split("", ' ');
    TEST_OP("split empty", sp != NULL && sp[0] == NULL);
    free_split(sp);

    s = ft_itoa(-42);
    TEST_STR("itoa", "-42", s);
    free(s);

    s = ft_itoa(-2147483648LL);
    TEST_STR("itoa int min", "-2147483648", s);
    free(s);
}

void test_fd(void)
{
    char path[] = "/tmp/tester_libft_fd.txt";
    int fd = open(path, O_CREAT | O_TRUNC | O_RDWR, 0600);
    char *output;
    char expected[] = "AHiHi\n42";

    if (fd < 0)
    {
        TEST_OP("fd setup", 0);
        return ;
    }
    ft_putchar_fd('A',fd);
    ft_putstr_fd("Hi",fd);
    ft_putendl_fd("Hi",fd);
    ft_putnbr_fd(42,fd);
    lseek(fd, 0, SEEK_SET);
    output = read_fd_output(fd);
    TEST_STR("fd output", expected, output);
    free(output);
    close(fd);
    unlink(path);
}

void test_list(void)
{
    int a=1,b=2;
    t_list *front;
    t_list *back;

    t_list *l = ft_lstnew(&a);
    TEST_OP("lstnew", l && l->content==&a);

    TEST_OP("lstsize null", ft_lstsize(NULL) == 0);
    TEST_OP("lstlast null", ft_lstlast(NULL) == NULL);

    if (!l)
        return ;

    front = ft_lstnew(&b);
    ft_lstadd_front(&l, front);
    TEST_OP("lstadd_front", l->content==&b);

    TEST_INT("lstsize",2,ft_lstsize(l));

    TEST_OP("lstlast", ft_lstlast(l)->content==&a);

    back = ft_lstnew(&a);
    ft_lstadd_back(&l, back);
    TEST_INT("lstadd_back",3,ft_lstsize(l));

    ft_lstdelone(ft_lstnew(&a), list_del);

    ft_lstadd_front(&l, NULL);
    TEST_INT("lstadd_front null", 3, ft_lstsize(l));

    ft_lstadd_back(&l, NULL);
    TEST_INT("lstadd_back null", 3, ft_lstsize(l));

    TEST_NO_CRASH("lstclear null ptr", ft_lstclear(NULL, list_del));

    ft_lstclear(&l,list_del);
    TEST_OP("lstclear", l==NULL);
}

/* ================= STRESS ================= */

void stress(void)
{
    char *big = malloc(1000000);
    TEST_OP("stress alloc", big != NULL);
    if (!big)
        return ;
    memset(big,'a',999999);
    big[999999]=0;
    TEST_INT("strlen big",999999,ft_strlen(big));
    free(big);
}

/* ================= MAIN ================= */

int main(void)
{
    printf("🔥 LIBFT TESTER 🔥\n\n");

    test_char_types();
    test_case();
    test_memory();
    test_strings();
    test_alloc();
    test_atoi();

    test_part2();
    test_fd();

    test_list();

    stress();

    printf("\nRESULT: %d passed | %d failed\n", g_passed, g_failed);

    return (g_failed != 0);
}


