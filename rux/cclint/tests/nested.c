int g(int x, int y) {
  int r = 0;
  switch (x) {
    case 1:
      switch (y) {
        case 2: r = 1;
        case 3: r = 2; break;
      }
    case 4:
      r = 3;
      break;
    case 5: {
      r = 4;
      break;
    }
    case 6:
      for (;;) { r++; }
    case 7:
      while (r < 3) r++;
    case 8:
      if (r) { return r; } else { break; }
    case 9:
      goto out;
    case 10:
      r++; /* FALL THROUGH */
    case 11:
      r++;
    default:
      break;
  }
out:
  return r;
}
