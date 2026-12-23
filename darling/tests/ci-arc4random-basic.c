// CFLAGS:
// arc4random still works: large buffers are filled, and parent and forked child draw different numbers.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
int main(void)
{
	static unsigned char b[100000];
	int zero = 0, p[2], status = -1;
	arc4random_buf(b, sizeof b);
	for (size_t i = 0; i < sizeof b; i++) zero += b[i] == 0;
	pipe(p);
	uint32_t mine[4], theirs[4] = {0};
	pid_t pid = fork();
	arc4random_buf(mine, sizeof mine);
	if (pid == 0) { write(p[1], mine, sizeof mine); _exit(0); }
	read(p[0], theirs, sizeof theirs);
	waitpid(pid, &status, 0);
	int ok = zero < 1000 && status == 0 && memcmp(mine, theirs, sizeof mine) != 0 && arc4random_uniform(10) < 10;
	printf("%s: %d zero bytes of 100000, child status %#x\n", ok ? "PASS" : "FAIL", zero, status);
	return !ok;
}
