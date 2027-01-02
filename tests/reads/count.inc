uint64_t reads_ops, reads_calls, reads_jets, reads_burns, reads_ford[2];

void
reads_begin(unsigned rev, unsigned phase)
{
  reads_ops = reads_calls = reads_jets = reads_burns = 0;
  reads_ford[0] = reads_ford[1] = 0;
}

void
reads_end(void)
{
}

void
reads_test(void)
{
  _exit(4);
}
