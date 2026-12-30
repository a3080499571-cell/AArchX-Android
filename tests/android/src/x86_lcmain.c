/* x86_64 guest with a normal LC_MAIN entry (main(argc, argv, envp), not
   _start): main returns 42 when argc==1, argv[0] is valid and starts with
   '/', so the Android run path has to put argc in rdi and argv in rsi (as
   dyld does). */
int main(int argc, char **argv)
{
    if (argc != 1)
        return 1;
    if (!argv || !argv[0])
        return 2;
    if (argv[0][0] != '/')
        return 3;
    return 42;
}
