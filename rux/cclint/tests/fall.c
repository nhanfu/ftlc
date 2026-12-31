int f(int x) {
  int r = 0;
  switch (x) {
    case 0:
    case 1:
      r = 1;
    case 2:
      r = 2;
      break;
    case 3:
      r = 3;
      /* fallthrough */
    case 4:
      r = 4;
      // falls through
    case 5:
      r = 5;
    case 6:
      break;
    case 7:
      r = 7;
      return r;
    case 8:
      if (x) r = 1; else return 0;
    case 9:
      if (x) return 1; else return 0;
    case 10: {
      r = 10;
    }
    case 11:
      r = 1;
      r = 2;
      r = 3;
      r = 4;
      r = 5;
    default:
      r = 6;
  }
  return r;
}
