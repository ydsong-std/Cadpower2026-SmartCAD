dcl_settings : default_dcl_settings { audit_level = 0;}

cvt : dialog 
{
	label = "TEXT CONVERTING TOOL";
	: column
	{
		: list_box
        {
			label = "Convert List";
			key   = "con_lst";
			tabs = "20 25";
			width = 50;
			height = 10;
        }
		: edit_box
        {
			label = "English :";
			key   = "eng";
			edit_width = 15;
        }
		: edit_box
        {
			label = "Korean :";
			key   = "kor";
			edit_width = 15;
        }
		: row
		{
			: button
            {
				label    = "Append";
                key      = "app";
                mnemonic = "A";
            }
			: button
            {
				label    = "Modify";
                key      = "mod";
                mnemonic = "M";
            }
			: button
            {
				label    = "Delete";
                key      = "del";
                mnemonic = "D";
            }
		}
		: boxed_row
		{
			label    = "How";
			: radio_button
            {
				label    = "to English";
                key      = "toeng";
                mnemonic = "E";
            }
			: radio_button
            {
				label    = "to Korean";
                key      = "tokor";
                mnemonic = "K";
            }
		}
	}
	spacer_1;
	ok_cancel;
}
