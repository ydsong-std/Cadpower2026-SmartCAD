dcom : dialog {
    label = "DIM / NUMBER COMMA INPUT";
       :boxed_row {
        label = "Comma & Dot";
         : radio_button {
            label     = "Comma ";
            mnemonic  = "C";
            key       = "C";
        }
        : radio_button {
           label     = "Dot";
           mnemonic  = "D";
           key       = "D";
        }
      }
      :boxed_row {
      label = "Insert or Del";
        : radio_button {
           label     = "Insert ";
           mnemonic  = "I";
           key       = "A";
       }
       : radio_button {
          label     = "Delete ";
          mnemonic  = "e";
          key       = "B";
       }
     }
     spacer_1;
   ok_cancel;
 }

