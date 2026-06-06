blmake : dialog {
      label = "BLOCK MAKE TOOLS";
      : column {
         : edit_box {
           label = "Block Name : ";
           mnemonic = "N";
           key = "bname";
           edit_with = 8;
           edit_limits = 8;
           }
	}
      : boxed_column {
         : row {
             : button {
               label = "Block + Insert";
               mnemonic = "I";
               is_default = true;
               key = "bi" ;
               }
            }
         : row {
             : button {
               label = "WBlock + Insert";
               mnemonic = "W";
               is_default = true;
               key = "wbi" ;
               }
            }
          : row {
             : button {
               label = "Wblock + Xref  ";
               mnemonic = "X";
               is_default = true;
               key = "wxi" ;
               }
            }

      }
      spacer_1;
      : row
      {
        alignment = centered;
        fixed_width = true;
           : button
           {
              label       = "Exit";
              key         = "cancel";
              width       = 8;
              mnemonic    = "E";
              is_cancel   = true;
           }
       }
  }

b_repl : dialog {
    label = "WARNING";
    : paragraph {
        : text_part {
            label = "Do you want Replace it?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : button {
            label = "Replace";
            mnemonic = "R";
            key = "yes";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : default_button {
            label = "Cancel";
            mnemonic = "C";
            key = "no";
            width = 8;
        }
    }
}

b_exists : dialog {
    label = "WARNING";
    : paragraph {
        : text_part {
            label = "A Block with this name already exists in the drawing.";
        }
        : text_part {
            label = "Do you want to Redefine it?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : button {
            label = "Redefine";
            mnemonic = "R";
            key = "yes";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : default_button {
            label = "Cancel";
            mnemonic = "C";
            key      = "no";
            width    = 8;
        }
    }
}