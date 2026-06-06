SYMBOL:dialog{
    label="Symbol select";
    :column{
         :row{
              //:boxed_column{
              //     label="Foot";
              //     :image_button{
              //          key="F_IMG";
              //          width=13;
              //          height=4.5;
              //          color=0;
              //     }
              //}
              :boxed_column{
                   label="Column";
                   :image_button{
                        key="C_IMG";
                        width=13;
                        height=4.5;
                        color=0;
                   }
              }
              :boxed_column{
                   label="Wall";
                   :image_button{
                        key="W_IMG";
                        width=13;
                        height=4.5;
                        color=0;
                   }
              }
         }
         :spacer_1{
         }
         :row{
              :boxed_column{
                   label="Beam";
                   :image_button{
                        key="B_IMG";
                        width=13;
                        height=4.5;
                        color=0;
                   }
              }
              :boxed_column{
                        label="Gird";
                   :image_button{
                        key="G_IMG";
                        width=13;
                        height=4.5;
                        color=0;
                   }
              }
              //:boxed_column{
              //          label="Slab";
              //     :image_button{
              //          key="S_IMG";
              //          width=13;
              //          height=4.5;
              //          color=0;
              //     }
              //}
         }
         :spacer_1{
         }
         :row{
              :edit_box{
                   label="Text Height";
                   key="TXT_SIZE";
                   edit_width=6;
                   edit_limit=6;
              }
              :text{
                   label="                              ";
              }
         }
    }
    ok_cancel;
}

TAE:dialog{
    label="Symbol";
    :column{
         :row{
              :image_button{
                   width=10;
                   height=3;
                   key="0";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
              :image_button{
                   width=10;
                   height=3;
                   key="1";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
         }
         :row{
              :image_button{
                   width=10;
                   height=3;
                   key="2";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
              :image_button{
                   width=10;
                   height=3;
                   key="3";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
         }
         :row{
              :image_button{
                   width=10;
                   height=3;
                   key="4";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
              :image_button{
                   width=10;
                   height=3;
                   key="5";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
         }
         :row{
              :image_button{
                   width=10;
                   height=3;
                   key="6";
                   color=0;
                   fixed_width=true;
                   fixed_height=true;
              }
              :spacer_1{
              }
         }
    }
    ok_cancel;
}
