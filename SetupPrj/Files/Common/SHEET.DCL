SHEET:dialog{
    label="용지 및 축척 설정";
    :column{
         :popup_list{
              label="Sheet";
              key="용지";
              list="A0\nA1\nA2\nA3\nA4";
         }
         :edit_box{
              label="축척";
              key="SCALE";
         }
         :edit_box{
              label="X 분할";
              key="X_DIV";
         }
         :edit_box{
              label="Y 분할";
              key="Y_DIV";
         }
         :row{
              :text{
                   label="총계 : ";
              }
              :text{
                   key="REC";
                   width=4;
              }
         }
    }
    ok_cancel;
}

SHEET1:dialog{
    label="용지 및 축척 설정";
    :column{
         :popup_list{
              label="Sheet";
              key="용지";
              list="A0\nA1\nA2\nA3\nA4";
         }
         :edit_box{
              label="축척";
              key="SCALE";
         }
         :row{
              :text{
                   label="총계 : ";
              }
              :text{
                   key="REC";
                   width=4;
              }
         }
    }
    ok_cancel;
}
SHEET2:dialog{
    label="용지 및 축척 설정";
    :column{
         :popup_list{
              label="용지";
              key="SHEET";
              list="A0\nA1\nA2\nA3\nA4";
         }
         :edit_box{
              label="축척";
              key="SCALE";
         }
    }
    ok_cancel;
}
