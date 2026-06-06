//----------------------
// DLIST.DCL
//----------------------
dcl_settings : default_dcl_settings { audit_level = 0; }

drlist : dialog  {
    aspect_ratio = 0;
    label = "도면 리스트 작성";

    : list_box {
        label        = "번호  도면 이름                         스케일 비고";
        mnemonic     = "D";
        key          = "dr_list";
        width        =  76;
        height       = 10;
        allow_accept = true;
    }
    :row{
    : column {
        label = "Item";
            : edit_box{
                label="번호:";
                key = "d_code";
                mnemonic = "C"; edit_width=6; edit_limit=6; allow_accept = true;
            }
            : edit_box{
                label="이름:";
                key = "d_name";
                mnemonic = "N"; edit_width=45; edit_limit=45; allow_accept = true;
            }
            : edit_box{
                label="스케일:";
                key = "d_scale";
                mnemonic = "S"; edit_width = 6; edit_limit = 6; allow_accept = true;
            }
            : edit_box{
                label="비고:";
                key = "d_rem";
                mnemonic = "R"; edit_width = 12; edit_limit = 12; allow_accept = true;
            }
     }
     :column{
      label="도면 설정";
            : edit_box{
                label="문자 높이:";
                key = "d_th";
                mnemonic = "H"; edit_width = 2; edit_limit = 2; allow_accept = true;
            }
            : edit_box{
                label="라인 간격:";
                key = "d_ls";
                mnemonic = "L"; edit_width = 2; edit_limit = 2; allow_accept = true;
            }
            :popup_list{
             label="문자 스타일";
             key="d_ts";
             mnemonic="T";
             edit_width=8;
            }
     }
    }
    spacer_1;
    : row {
        : button {
            label = " 열기 ";
            key = "fp_lst";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "O";
        }
        : button {
            label = "추가";
            key = "add_data";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "A";
        }
        : button {
            label = "삭제 ";
            key   = "rem_data" ;
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "E";
        }
        : button {
            label = "삽입";
            key = "ins_data";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "I";
        }
        : button {
            label = " 실행  ";
            key = "run_data";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "u";
        }
        : button {
            label = " 끝내기  ";
            key = "cancel";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            is_cancel       = true;
            mnemonic = "x";
        }
    }
}


