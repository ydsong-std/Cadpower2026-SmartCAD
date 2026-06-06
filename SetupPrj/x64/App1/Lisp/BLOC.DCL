 bloc : dialog {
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
                label = "Old Block";
                key   = "oo";
                mnemunic = "o";
              }
              : edit_box {
                label = "New Block";
                key   = "nn";
                mnemunic = "n";
              }
           }
           spacer_1;
          ok_cancel;

    }


