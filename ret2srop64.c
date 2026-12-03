#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char srop_scratch[32] __attribute__((aligned(16)));
const char proof_message[] = "CTFWIKI_SROP_OK\n";

__asm__(
    ".section .rodata\n"
    "srop_stage_prompt:\n"
    ".ascii \"[srop] stage2 ready: send exactly 15 bytes\\n\"\n"
    ".set srop_stage_prompt_len, .-srop_stage_prompt\n"
    ".text\n");

__attribute__((naked, used)) void syscall_ret(void) {
    __asm__("syscall; ret;");
}

__attribute__((naked, used)) void stage_read(void) {
    __asm__(
        "mov $1, %edi\n"
        "lea srop_stage_prompt(%rip), %rsi\n"
        "mov $srop_stage_prompt_len, %edx\n"
        "call write@PLT\n"
        "xor %edi, %edi\n"
        "lea srop_scratch(%rip), %rsi\n"
        "mov $15, %edx\n"
        "call read@PLT\n"
        "ret;\n");
}

__attribute__((naked, used)) void vulnerable(void) {
    __asm__ volatile(
        "push %rbp\n"
        "mov %rsp, %rbp\n"
        "sub $64, %rsp\n"
        "lea -64(%rbp), %rsi\n"
        "mov $512, %edx\n"
        "xor %edi, %edi\n"
        "call read@PLT\n"
        "leave\n"
        "ret;\n");
}

__attribute__((naked, used, noreturn)) void finish(void) {
    __asm__(
        "mov $60, %eax\n"
        "xor %edi, %edi\n"
        "syscall\n");
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    puts("[srop] local target ready; NX stack, offset=72");
    vulnerable();
    return 0;
}
