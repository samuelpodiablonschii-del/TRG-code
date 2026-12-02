// Linux command-line entry point for the TRG shared runtime.
int trg_embedded_main(int argc, char** argv);

int main(int argc, char** argv) {
    return trg_embedded_main(argc, argv);
}
