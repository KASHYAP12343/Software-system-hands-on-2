/*============================================================================
Name : 3.c
Author : KASHYAP DHAMELIYA
Roll No : MT2025063
Description : 3. Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 26th Sep, 2025
============================================================================
*/
#include <sys/time.h>
#include <sys/resource.h>
#include <stdio.h>

void print(const char *text, rlim_t soft, rlim_t hard, const char *unit)
{
    printf("%s - \n", text);

    printf("\tSoft Limit: ");
    if (soft == RLIM_INFINITY)
        printf("Unlimited\n");
    else
        printf("%ld %s\n", (long)soft, unit);

    printf("\tHard Limit: ");
    if (hard == RLIM_INFINITY)
        printf("Unlimited\n");
    else
        printf("%ld %s\n", (long)hard, unit);
}

int main()
{
    int status;
    struct rlimit resourceLimits;

    printf("Before updating limits:\n");

    // RLIMIT_STACK -> Maximum size of the process stack
    status = getrlimit(RLIMIT_STACK, &resourceLimits);
    if (status == -1)
        perror("Error while getting RLIMIT_STACK!");
    else
        print("Maximum size of the process stack", resourceLimits.rlim_cur, resourceLimits.rlim_max, "bytes");

    printf("\nChoosing new resource limits...\n");

    struct rlimit newresourceLimits;
    newresourceLimits.rlim_cur = resourceLimits.rlim_max; // keep within hard limit
    newresourceLimits.rlim_max = resourceLimits.rlim_max; // cannot exceed this as non-root

    status = setrlimit(RLIMIT_STACK, &newresourceLimits);
    if (status == -1)
        perror("Error while setting RLIMIT_STACK!");
    else
        printf("Stack limit successfully updated.\n");

    printf("\nAfter updating limits:\n");

    status = getrlimit(RLIMIT_STACK, &resourceLimits);
    if (status == -1)
        perror("Error while getting RLIMIT_STACK!");
    else
        print("Maximum size of the process stack", resourceLimits.rlim_cur, resourceLimits.rlim_max, "bytes");

    return 0;
}

/*./a.out
Before updating limits:
Maximum size of the process stack - 
	Soft Limit: 8388608 bytes
	Hard Limit: Unlimited

Choosing new resource limits...
Stack limit successfully updated.

After updating limits:
Maximum size of the process stack - 
	Soft Limit: Unlimited
	Hard Limit: Unlimited

*/
