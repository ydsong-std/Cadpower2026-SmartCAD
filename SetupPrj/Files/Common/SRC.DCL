SRC:dialog{
    label="철근콘크리트 구조 표준도 생성";
    :column{
         :boxed_row{
              label="지반 기초 사항";
              :row{
                   :edit_box{
                        label="허용지내력 :";
                        key="T1";
                        edit_width=5;
                        edit_limit=5;
                   }
                   :text{
                        label="Ton/m2";
                   }
              }
              :row{
                   :edit_box{
                        label="지하수위 :";
                        key="T2";
                        edit_width=5;
                        edit_limit=5;
                   }
                   :text{
                        label="M";
                   }
              }
         }
         :spacer{
         }
         :boxed_row{
              label="재료의 강도";
              :column{
                   :boxed_column{
                        label="콘크리트 강도";
                        :row{
                             :popup_list{
                                  label="버림 콘크리트 :";
                                  key="C1";
                                  edit_width=5;
                                  list="120\n150\n180\n210\n240\n270\n300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="무근 콘크리트 :";
                                  key="C2";
                                  edit_width=5;
                                  list="120\n150\n180\n210\n240\n270\n300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="기초 콘크리트 :";
                                  key="C3";
                                  edit_width=5;
                                  list="120\n150\n180\n210\n240\n270\n300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="기둥 및 옹벽   : ";
                                  key="C4";
                                  edit_width=5;
                                  list="120\n150\n180\n210\n240\n270\n300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="보 및 슬라브   : ";
                                  key="C5";
                                  edit_width=5;
                                  list="120\n150\n180\n210\n240\n270\n300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                   }
                   :spacer_1{
                   }
                   :boxed_column{
                        label="철근 직경 및 항복 강도";
                        :row{
                             :popup_list{
                                  label="철근 직경 :";
                                  key="CH1";
                                  edit_width=7;
                                  list="SD24\nSD30\nSD35\nSD40\nSD50";
                             }
                             :text{
                                  label="      ";
                             }
                        }
                        :spacer{
                        }
                        :row{
                             :popup_list{
                                  label="항복 강도 :      ";
                                  key="CH2";
                                  edit_width=7;
                                  list="2400\n3000\n3500\n4000\n5000";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                   }
              }
              :column{
                   :boxed_column{
                        label="강재 항복 강도";
                        :row{
                             :popup_list{
                                  label="H      형강    :";
                                  key="H1";
                                  edit_width=8;
                                  list="SS41\nSWS41A\nSWS41B\nSS50\nSWS50Y\nSWS53\nSWS58";
                             }
                             :popup_list{
                                  label=".     FY =";
                                  key="H1_1";
                                  edit_width=6;
                                  list="2400\n3300\n3600\n4100";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="LH    형강    :";
                                  key="H2";
                                  edit_width=8;
                                  list="SS41\nSWS41A\nSWS41B\nSS50\nSWS50Y\nSWS53\nSWS58";
                             }
                             :popup_list{
                                  label=".     FY =";
                                  key="H2_1";
                                  edit_width=6;
                                  edit_limit=4;
                                  list="2400\n3300\n3600\n4100";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="강  판          : ";
                                  key="H3";
                                  edit_width=8;
                                  list="SS41\nSWS41A\nSWS41B\nSS50\nSWS50Y\nSWS53\nSWS58";
                             }
                             :popup_list{
                                  label=".      FY =";
                                  key="H3_1";
                                  edit_width=6;
                                  list="2400\n3300\n3600\n4100";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="ㄴㄷ 형강    :";
                                  key="H4";
                                  edit_width=8;
                                  list="SS41\nSWS41A\nSWS41B\nSS50\nSWS50Y\nSWS53\nSWS58";
                             }
                             :popup_list{
                                  label=".     FY =";
                                  key="H4_1";
                                  edit_width=6;
                                  list="2400\n3300\n3600\n4100";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="원  형  강     :";
                                  key="H5";
                                  edit_width=8;
                                  list="SS41\nSWS41A\nSWS41B\nSS50\nSWS50Y\nSWS53\nSWS58";
                             }
                             :popup_list{
                                  label=".     FY =";
                                  key="H5_1";
                                  edit_width=6;
                                  list="2400\n3300\n3600\n4100";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="구조용 강관 :";
                                  key="H6";
                                  edit_width=8;
                                  list="SPS41\nSPSR41\nSPS50\nSPSR50";
                             }
                             :popup_list{
                                  label=".     FY =";
                                  key="H6_1";
                                  edit_width=6;
                                  list="2400\n3300";
                             }
                             :text{
                                  label="Kg/cm2";
                             }
                        }
                        :row{
                             :popup_list{
                                  label="볼    트       : ";
                                  key="H7";
                                  edit_width=8;
                                  list="F8T\nF10T\nF11T";
                             }
                             :text{
                                  label="                                          ";
                             }
                        }
                   }
                   :boxed_column{
                        label="파 일";
                        :popup_list{
                             label="파일 직경 :";
                             key="P1";
                             edit_width=7;
                             list="300\n350\n400";
                        }
                        :popup_list{
                             label="파일 타입 :";
                             key="P2";
                             edit_width=10;
                             list="R.C PILE\nP.C PILE\nPHC PILE";
                        }
                        :edit_box{
                             label="장기 허용 지내력 :";
                             key="P3";
                             edit_width=7;
                             edit_limit=7;
                        }
                   }
              }
         }
    }
    ok_cancel;
}
