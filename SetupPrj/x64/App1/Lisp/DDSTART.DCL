//
//    HDDSTART.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/8/16
//
//   Description
//
//
//   REVISION
//
//

ddstart
: dialog {
   label = "CADPOWER 시작하기";
   : row {
     : boxed_column {
        : image {
           key = "logo";
           width = 25;
           aspect_ratio = 0.75;
           color = black;

        }
       :row{
         :button{
            label = "File Name";
            key="ndn";
            fixed_width=true;
            allow_accept=true;
         }
         : edit_box {
            key   = "dwgname";
            edit_width = 16;
            edit_limit = 30;
            fixed_width = true;
         }
       }
       : edit_box {
            label = "Scale : 1/";
            key   = "scale";
            edit_width = 6;
            edit_limit = 6;
            fixed_width = true;
       }
     :row{
       : button {
            label = "Open File";
            key   = "file";
       }
       : button {
            label = "Default Manager";
            key   = "default";
       }
      }
     }
     : boxed_column {
        : text_part {
          label="힘에 힘을 더했다.";
        }
        : text_part {
          label="CADPOWER";
        }
        : text_part {
          label="(1996.03.01)";
        }
        : text_part {
          label="---------------------";
        }
        : text_part {
          label="개발자:";
        }
        : text_part {
          label="건축CAD기술연구소";
        }
        : text_part {
          label="Tel. 598-1486";
        }
        : text_part {
          label="---------------------";
        }
        : text_part {
          label="총판매원:";
        }
        : text_part {
          label="(주)건캐드";
        }
        : text_part {
          label="Tel. 584-6480";
        }
     }
   }
   ok_cancel;
}

dwg_exists : dialog {
    label ="Warning";
    : paragraph {
        : text_part {
            label ="The Drawing file already exists.";
        }
        : text_part {
            label = "Do you want to replace it?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : default_button {
            label = "Yes";
            mnemonic = /*MSG15*/"Y";
            key = "yes";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : button {
            label = "No";
            mnemonic = /*MSG17*/"N";
            key = "no";
            width = 8;
        }
    }
}



