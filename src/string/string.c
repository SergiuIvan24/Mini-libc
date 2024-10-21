// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	int n = strlen(source);
	for(int i = 0; i < n; i++){
		destination[i] = source[i];
	}
	destination[n] = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	for(size_t i = 0; i < len; i++){
		destination[i] = source[i];
	}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	int len1 = strlen(destination);
	int len2 = strlen(source);
	for(int i = len1; i < len1 + len2; i++){
		destination[i] = source[i - len1];
	}
	destination[len1 + len2] = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
    size_t dest_len = strlen(destination); // Find the length of destination
    size_t i;

    for (i = 0; i < len && source[i] != '\0'; i++) {
        destination[dest_len + i] = source[i];
    }
    destination[dest_len + i] = '\0';

    return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);
    for (size_t i = 0; i < len1 && i < len2; i++) {
        if (str1[i] < str2[i]) {
            return -1;
        } else if (str1[i] > str2[i]) {
            return 1;
        }
    }
    if (len1 < len2) {
        return -1;
    } else if (len1 > len2) {
        return 1;
    }
    return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	for (size_t i = 0; i < len; i++) {
        if (str1[i] < str2[i]) {
            return -1;
        } else if (str1[i] > str2[i]) {
            return 1;
        }
        if (str1[i] == '\0' || str2[i] == '\0') {
            break;
        }
    }
    return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	while((*str) != '\0'){
		if((*str) == c){
			return (char *)str;
		}
		str++;
	}
	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	char *poz = NULL;
	while((*str) != '\0'){
		if((*str) == c){
			poz = (char*)str;
		}
		str++;
	}
	return poz;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	if (*needle == '\0') {
        return (char *)haystack;
    }
    while (*haystack != '\0') {
        const char *c1 = haystack;
        const char *c2 = needle;
        while (*c1 != '\0' && *c2 != '\0' && *c1 == *c2) {
            c1++;
            c2++;
        }
        if (*c2 == '\0') {
            return (char*)haystack;
        }
        haystack++;
    }
    return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	char *poz = NULL;
	if (*needle == '\0') {
        return (char *)haystack;
    }
    while (*haystack != '\0') {
        const char *c1 = haystack;
        const char *c2 = needle;
        while (*c1 != '\0' && *c2 != '\0' && *c1 == *c2) {
            c1++;
            c2++;
        }
        if (*c2 == '\0') {
            poz = (char*)haystack;
        }
        haystack++;
    }
    return poz;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	char *c1 = destination;
	char *c2 = (char*)source;
	for(size_t i = 0; i < num; i++){
		c1[i] = c2[i];
	}
	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	char *c1 = destination;
	char *c2 = (char*)source;
	if(c1 > c2){
		for(int i = num-1; i >= 0; i--){
			c1[i] = c2[i];
		}
		return NULL;
	}
	for(size_t i = 0; i < num; i++){
		c1[i] = c2[i];
	}
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	char *c1 = (char*)ptr1;
	char *c2 = (char*)ptr2;
	while(num > 0){
		if((*c1) != (*c2)){
			if((*c1) > (*c2)){
				return 1;
			}else {
				return -1;
			}
		}
		num--;
	}
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	char *p = source;
	while(num > 0) {
		(*p) = value;
		num -= 1;
		p++;
	}
	return source;
}
