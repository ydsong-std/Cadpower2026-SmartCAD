dcl_settings : default_dcl_settings { audit_level = 0;}

pgp : dialog {
	label = "PGP FILE EDIT";
    : row {
		: column {
			: list_box {
				label ="Short-key Name       Command";
				key   = "pgp_list";
				width = 30;
				height = 10;
				fixed_width = true;
				fixed_height = true;
				tabs  = "15";
			}
				: edit_box
				{
					label = "Short-key Name :";
					key   = "name";
					edit_width = 10;
					edit_limit = 10;
					fixed_width = true;
					width = 30;
				}
				: edit_box
				{
					label = "Command :";
					key   = "command";
					edit_width = 10;
					edit_limit = 10;
					fixed_width = true;
					width = 30;
				}
		}// column
		:column
		{
			:spacer	{	height = 2;	}
                        :ok_cancel : row {
				: column {
					fixed_width = true;
					alignment = centerd;
					:ok_button	{	width = 10;	}
					:spacer	{	width = 2;	}
					:cancel_button	{	width = 10;	}
					:spacer	{	width = 2;	}
				}
			}
                        spacer_1;
			: button {
				label = "Add";
				key   = "add";
				width = 10;
			}
			: button {
				label = "Delete";
				key   = "delete";
				width = 10;
			}
			: button {
				label = "Update";
				key   = "update";
				width = 10;
			}
                     
		}
	} //row
    spacer_1;
    //ok_cancel;
}
