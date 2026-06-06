 blch : dialog {
         label = " BLOCK CHANGE TOOL ";
          : list_box {
              label    = "Block List ";
              key      = "bb";
              mnemonic = "B";
           }
          : button {
              label    = " Select Object ";
              key      = "ss";
              mnemonic = "S";
            }
          : boxed_column {
              label = " Change";
              : row {
                  : radio_button {
                      label = "Old Block";
                      key   = "oo1";
                    }
                  : radio_button {
                      label = "New Block";
                      key   = "n1n";
                    }
               }
              : edit_box {
                label = "old block";
                key   = "oo";
                mnemunic = "o";
              }
              : edit_box {
                label = "new block";
                key   = "nn";
                mnemunic = "n";
              }
           }
          ok_cancel;

    }


