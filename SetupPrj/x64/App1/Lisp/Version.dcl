VERINFO : dialog {
	label = "Version Info";
    
	:boxed_column {
		label = "CadPower";
		: row {
			: text {		
				label = "Current Version : ";
				text_width = 24;
			}
			: edit_box {
				key = "txtVer";
				fixed_width = true;            
				edit_width = 20;
			}
		}
		: row {
			: text {		
				label = "Updated Date : ";
				text_width = 24;
			}
			: edit_box {
				key = "txtDate";
				fixed_width = true;            
				edit_width = 20;
			}
		}
	}

	spacer_1;
    ok_only;
}