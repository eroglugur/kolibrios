
sz htext,'TINYPAD ',APP_VERSION

; Language support for locales: ru_RU (CP866), en_US, it_IT, et_EE, es_ES.
; tr_TR (CP857, rendered by the tr_TR kernel build).

menubar_res main_menu,\
  ru_RU,'î†©´'	,mm.File    ,onshow.file   ,\
  ru_RU,'è‡†¢™†'	,mm.Edit    ,onshow.edit   ,\
  ru_RU,'èÆ®·™'	,mm.Search  ,onshow.search ,\
  ru_RU,'á†Ø„·™'	,mm.Run     ,onshow.run    ,\
  ru_RU,'äÆ§®‡Æ¢™†',mm.Encoding,onshow.recode ,\
  ru_RU,'éØÊ®®'	,mm.Options ,onshow.options,\
\
  en_US,'File'	,mm.File    ,onshow.file   ,\
  en_US,'Edit'	,mm.Edit    ,onshow.edit   ,\
  en_US,'Search'	,mm.Search  ,onshow.search ,\
  en_US,'Run'	,mm.Run     ,onshow.run    ,\
  en_US,'Encoding'	,mm.Encoding,onshow.recode ,\
  en_US,'Options'	,mm.Options ,onshow.options,\
\
  it_IT,'File'	,mm.File    ,onshow.file   ,\
  it_IT,'Modificare'	,mm.Edit    ,onshow.edit   ,\
  it_IT,'Ricerca'	,mm.Search  ,onshow.search ,\
  it_IT,'Correre'	,mm.Run     ,onshow.run    ,\
  it_IT,'Codifica'	,mm.Encoding,onshow.recode ,\
  it_IT,'Opzioni'	,mm.Options ,onshow.options,\
\
  et_EE,'Fail'	,mm.File    ,onshow.file   ,\
  et_EE,'Muuda'	,mm.Edit    ,onshow.edit   ,\
  et_EE,'Otsi'	,mm.Search  ,onshow.search ,\
  et_EE,'K‰ivita'	,mm.Run     ,onshow.run    ,\
  et_EE,'Kodeering',mm.Encoding,onshow.recode ,\
  et_EE,'Seaded'	,mm.Options ,onshow.options,\
\
  es_ES,'Archivo'	,mm.File    ,onshow.file   ,\
  es_ES,'Editar'	,mm.Edit    ,onshow.edit   ,\
  es_ES,'Buscar'	,mm.Search  ,onshow.search ,\
  es_ES,'Ejecutar'	,mm.Run     ,onshow.run    ,\
  es_ES,'CodificaciÛn',mm.Encoding,onshow.recode,\
  es_ES,'Opciones'	,mm.Options ,onshow.options,\
\
  tr_TR,'Dosya'	,mm.File    ,onshow.file   ,\
  tr_TR,'DÅzenle'	,mm.Edit    ,onshow.edit   ,\
  tr_TR,'Ara'	,mm.Search  ,onshow.search ,\
  tr_TR,'Äalçütçr'	,mm.Run     ,onshow.run    ,\
  tr_TR,'Kodlama'	,mm.Encoding,onshow.recode ,\
  tr_TR,'Seáenekler'	,mm.Options ,onshow.options

popup_res mm.File,\
  ru_RU,'çÆ¢Î©'	 ,'Ctrl+N'	,New	,\
  ru_RU,'é‚™‡Î‚Ï...','Ctrl+O'	,Open	,\
  ru_RU,'ëÆÂ‡†≠®‚Ï' ,'Ctrl+S'	,Save	,\
  ru_RU,'ëÆÂ‡†≠®‚Ï ™†™...','Ctrl+Shift+S',SaveAs,\
  ru_RU,'-','',,\
  ru_RU,'á†™‡Î‚Ï'	 ,'Ctrl+F4'	,Close	,\
  ru_RU,'-','',,\
  ru_RU,'ÇÎÂÆ§'	 ,'Alt+X'	,Exit	,\
\
  en_US,'New'	 ,'Ctrl+N'	,New	,\
  en_US,'Open...'	 ,'Ctrl+O'	,Open	,\
  en_US,'Save'	 ,'Ctrl+S'	,Save	,\
  en_US,'Save as...','Ctrl+Shift+S',SaveAs	,\
  en_US,'-','',,\
  en_US,'Close'	 ,'Ctrl+F4'	,Close	,\
  en_US,'-','',,\
  en_US,'Exit'	 ,'Alt+X'	,Exit	,\
\
  it_IT,'Nuovo'	 ,'Ctrl+N'	,New	,\
  it_IT,'Aperto...'	 ,'Ctrl+O'	,Open	,\
  it_IT,'Salva'	 ,'Ctrl+S'	,Save	,\
  it_IT,'Salva come...','Ctrl+Shift+S',SaveAs	,\
  it_IT,'-','',,\
  it_IT,'Chiudi'	 ,'Ctrl+F4'	,Close	,\
  it_IT,'-','',,\
  it_IT,'Uscita'	 ,'Alt+X'	,Exit	,\
\
  et_EE,'Uus'	,'Ctrl+N'	,New	,\
  et_EE,'Ava...'	,'Ctrl+O'	,Open	,\
  et_EE,'Salvesta'	,'Ctrl+S'	,Save	,\
  et_EE,'Salvesta nimega...','Ctrl+Shift+S',SaveAs,\
  et_EE,'-','',,\
  et_EE,'Sulge'	,'Ctrl+F4'	,Close	,\
  et_EE,'-','',,\
  et_EE,'V‰lju'	,'Alt+X'	,Exit	,\
\
  es_ES,'Nuevo'	,'Ctrl+N' ,New	,\
  es_ES,'Abrir...'	,'Ctrl+O' ,Open	,\
  es_ES,'Guardar'	,'Ctrl+S' ,Save	,\
  es_ES,'Guardar como...','Ctrl+Shift+S',SaveAs,\
  es_ES,'-','',,\
  es_ES,'Cerrar'	,'Ctrl+F4',Close,\
  es_ES,'-','',,\
  es_ES,'Salir'	,'Alt+X'  ,Exit,\
\
  tr_TR,'Yeni'	,'Ctrl+N'	,New	,\
  tr_TR,'Aá...'	,'Ctrl+O'	,Open	,\
  tr_TR,'Kaydet'	,'Ctrl+S'	,Save	,\
  tr_TR,'Farklç kaydet...','Ctrl+Shift+S',SaveAs,\
  tr_TR,'-','',,\
  tr_TR,'Kapat'	,'Ctrl+F4'	,Close	,\
  tr_TR,'-','',,\
  tr_TR,'Äçkçü'	,'Alt+X'	,Exit	

popup_res mm.Edit,\
  ru_RU,'ÇÎ‡•ß†‚Ï'		,'Ctrl+X',Cut	,\
  ru_RU,'äÆØ®‡Æ¢†‚Ï'	,'Ctrl+C',Copy	,\
  ru_RU,'Ç·‚†¢®‚Ï'		,'Ctrl+V',Insert,\
  ru_RU,'ì§†´®‚Ï'		,''	 ,Delete,\
  ru_RU,'-','',,\
  ru_RU,'ÇÎ§•´®‚Ï ¢·Ò'	,'Ctrl+A',SelAll,\
\
  en_US,'Cut'	 ,'Ctrl+X',Cut   ,\
  en_US,'Copy'	 ,'Ctrl+C',Copy  ,\
  en_US,'Paste'	 ,'Ctrl+V',Insert,\
  en_US,'Delete'	 ,''	  ,Delete,\
  en_US,'-','',,\
  en_US,'Select all','Ctrl+A',SelAll,\
\
  it_IT,'Taglio'	 ,'Ctrl+X',Cut   ,\
  it_IT,'Copia'	 ,'Ctrl+C',Copy  ,\
  it_IT,'Incolla'	 ,'Ctrl+V',Insert,\
  it_IT,'Elimina'	 ,'' ,Delete,\
  it_IT,'-','',,\
  it_IT,'Seleziona tutto','Ctrl+A',SelAll,\
\
  et_EE,'Lıika'	,'Ctrl+X',Cut	,\
  et_EE,'Kopeeri'	,'Ctrl+C',Copy	,\
  et_EE,'Kleebi'	,'Ctrl+V',Insert,\
  et_EE,'Kustuta'	,''	 ,Delete,\
  et_EE,'-','',,\
  et_EE,'Vali kıik','Ctrl+A',SelAll,\
\
  es_ES,'Cortar'	,'Ctrl+X',Cut	,\
  es_ES,'Copiar'	,'Ctrl+C',Copy	,\
  es_ES,'Pegar'	,'Ctrl+V',Insert,\
  es_ES,'Eliminar'	,''	 ,Delete,\
  es_ES,'-','',,\
  es_ES,'Seleccionar todo','Ctrl+A',SelAll,\
\
  tr_TR,'Kes'	,'Ctrl+X',Cut	,\
  tr_TR,'Kopyala'	,'Ctrl+C',Copy	,\
  tr_TR,'Yapçütçr'	,'Ctrl+V',Insert,\
  tr_TR,'Sil'		,'' ,Delete,\
  tr_TR,'-','',,\
  tr_TR,'TÅmÅnÅ seá','Ctrl+A',SelAll,

popup_res mm.Search,\
  ru_RU,'è•‡•©‚®...' ,'Ctrl+G',Position,\
  ru_RU,'-','',,\
  ru_RU,'ç†©‚®...'   ,'Ctrl+F',Find    ,\
  ru_RU,'ç†©‚® §†´••','F3'    ,FindNext,\
  ru_RU,'á†¨•≠®‚Ï...','Ctrl+H',Replace ,\
\
  en_US,'Position...','Ctrl+G',Position,\
  en_US,'-','',,\
  en_US,'Find...'    ,'Ctrl+F',Find    ,\
  en_US,'Find next'  ,'F3'    ,FindNext,\
  en_US,'Replace...' ,'Ctrl+H',Replace ,\
\
  it_IT,'Posizione...','Ctrl+G',Position,\
  it_IT,'-','',,\
  it_IT,'Trova...'    ,'Ctrl+F',Find    ,\
  it_IT,'Trova il prossimo'  ,'F3'    ,FindNext,\
  it_IT,'Sostituire...' ,'Ctrl+H',Replace ,\
\
  et_EE,'Positsioon...','Ctrl+G',Position,\
  et_EE,'-','',,\
  et_EE,'Leia...'      ,'Ctrl+F',Find    ,\
  et_EE,'Leia j‰rgmine','F3'    ,FindNext,\
  et_EE,'Asenda...'    ,'Ctrl+H',Replace ,\
\
  es_ES,'PosiciÛn...'  ,'Ctrl+G',Position,\
  es_ES,'-','',,\
  es_ES,'Buscar...'    ,'Ctrl+F',Find    ,\
  es_ES,'Buscar siguiente','F3' ,FindNext,\
  es_ES,'Reemplazar...','Ctrl+H',Replace,\
\
  tr_TR,'Konum...'	,'Ctrl+G',Position,\
  tr_TR,'-','',,\
  tr_TR,'Bul...'		,'Ctrl+F',Find	,\
  tr_TR,'Sonrakini bul','F3'	,FindNext,\
  tr_TR,'Deßiütir...'	,'Ctrl+H',Replace,

popup_res mm.Run,\
  ru_RU,'á†Ø„·‚®‚Ï'	,'F9'	  ,Run     ,\
  ru_RU,'á†Ø„·‚®‚Ï ¢ §•°†££•‡•','F10',Debug   ,\
  ru_RU,'äÆ¨Ø®´®‡Æ¢†‚Ï'	,'Ctrl+F9',Compile ,\
  ru_RU,'-','',,\
  ru_RU,'ÑÆ·™† Æ‚´†§™®'	,''	  ,DbgBoard,\
  ru_RU,'ë®·‚•¨≠Î• ‰„≠™Ê®®',''	  ,SysFuncs,\
\
  en_US,'Run'		,'F9'	  ,Run     ,\
  en_US,'Run in debugger'	,'F10'	  ,Debug   ,\
  en_US,'Compile'		,'Ctrl+F9',Compile ,\
  en_US,'-','',,\
  en_US,'Debug board'	,''	  ,DbgBoard,\
  en_US,'System functions'	,''	  ,SysFuncs,\
\
  it_IT,'Correre'		,'F9'	  ,Run     ,\
  it_IT,'Esegui nel debugger','F10',Debug   ,\
  it_IT,'Compilare','Ctrl+F9',Compile ,\
  it_IT,'-','',,\
  it_IT,'Scheda di debug'	,''	  ,DbgBoard,\
  it_IT,'Funzioni di sistema',''	  ,SysFuncs,\
\
  et_EE,'K‰ivita'		,'F9'	  ,Run     ,\
  et_EE,'K‰ivita aastal siluri','F10',Debug   ,\
  et_EE,'Kompileeri'	,'Ctrl+F9',Compile ,\
  et_EE,'-','',,\
  et_EE,'Silumis paneel'	,''	  ,DbgBoard,\
  et_EE,'S¸steemi funktsioonid',''	  ,SysFuncs,\
\
  es_ES,'Ejecutar'		,'F9'	  ,Run     ,\
  es_ES,'Ejecutar en el depurador','F10',Debug,\
  es_ES,'Compilar'		,'Ctrl+F9',Compile ,\
  es_ES,'-','',,\
  es_ES,'DepuraciÛn'	,''	  ,DbgBoard,\
  es_ES,'Funciones del sistema'   ,'',SysFuncs,\
\
  tr_TR,'Äalçütçr'		,'F9'	  ,Run	 ,\
  tr_TR,'Hata ayçklayçcçda áalçütçr','F10',Debug,\
  tr_TR,'Derle'		,'Ctrl+F9',Compile ,\
  tr_TR,'-','',,\
  tr_TR,'Hata panosu'	,'' ,DbgBoard,\
  tr_TR,'Sistem iülevleri'	,'' ,SysFuncs,

popup_res mm.Encoding,\
  @!,<'CP866  ',0x1A,' CP1251'>,'',CP866.CP1251,\
  @!,<'CP1251 ',0x1A,' CP866' >,'',CP1251.CP866,\
  @!,<'-'>,'',,\
  @!,<'CP866  ',0x1A,' KOI8-R'>,'',CP866.KOI8R ,\
  @!,<'KOI8-R ',0x1A,' CP866' >,'',KOI8R.CP866 ,\
  @!,<'-'>,'',,\
  @!,<'CP1251 ',0x1A,' KOI8-R'>,'',CP1251.KOI8R,\
  @!,<'KOI8-R ',0x1A,' CP1251'>,'',KOI8R.CP1251

popup_res mm.Options,\
  ru_RU,'ì¢•´®Á®‚Ï'	  ,'Ctrl +',ZoomIn	,\
  ru_RU,'ì¨•≠ÏË®‚Ï'	  ,'Ctrl -',ZoomOut	,\
  ru_RU,'-','',,\
  ru_RU,'çÆ¨•‡† ·‚‡Æ™'		,'',LineNumbers	,\
  ru_RU,'Å•ßÆØ†·≠Æ• ¢Î§•´•≠®•'	,'',SecureSel	,\
  ru_RU,'Ä¢‚Æ¨†‚®Á•·™®• ·™Æ°™®'	,'',AutoBrackets,\
  ru_RU,'Ä¢‚Æ¨†‚®Á•·™®© Æ‚·‚„Ø'	,'',AutoIndents	,\
  ru_RU,'éØ‚®¨†´Ï≠Æ• ·ÆÂ‡†≠•≠®•'	,'',OptimalFill	,\
  ru_RU,'-','',,\
  ru_RU,'Ç≠•Ë≠®© ¢®§...'		,'',Appearance	,\
\
  en_US,'Zoom in'		  ,'Ctrl +',ZoomIn	,\
  en_US,'Zoom out'		  ,'Ctrl -',ZoomOut	,\
  en_US,'-','',,\
  en_US,'Line numbers'		,'',LineNumbers	,\
  en_US,'Secure selection'		,'',SecureSel	,\
  en_US,'Automatic brackets'	,'',AutoBrackets,\
  en_US,'Automatic indents'	,'',AutoIndents	,\
  en_US,'Optimal fill on saving'	,'',OptimalFill	,\
  en_US,'-','',,\
  en_US,'Appearance...'		,'',Appearance	,\
\
  it_IT,'Ingrandire'		  ,'Ctrl +',ZoomIn	,\
  it_IT,'Rimpicciolisci'		  ,'Ctrl -',ZoomOut	,\
  it_IT,'-','',,\
  it_IT,'Numeri di riga'		,'',LineNumbers	,\
  it_IT,'Selezione sicura'		,'',SecureSel	,\
  it_IT,'Staffe automatiche'	,'',AutoBrackets,\
  it_IT,'Rientri automatici'	,'',AutoIndents	,\
  it_IT,'Combina spazi'	,'',OptimalFill	,\
  it_IT,'-','',,\
  it_IT,'Aspetto...'		,'',Appearance	,\
\
  et_EE,'Zoom in'		  ,'Ctrl +',ZoomIn	,\
  et_EE,'Zoom out'		  ,'Ctrl -',ZoomOut	,\
  et_EE,'-','',,\
  et_EE,'Rea numbrid'		,'',LineNumbers	,\
  et_EE,'Turvaline valimine'	,'',SecureSel	,\
  et_EE,'Automaatsed sulud'	,'',AutoBrackets,\
  et_EE,'Automaatsed taandread'	,'',AutoIndents	,\
  et_EE,'Optimaalne t‰itmine salvestamisel','',OptimalFill,\
  et_EE,'-','',,\
  et_EE,'V‰limus...'		,'',Appearance	,\
\
  es_ES,'Zoom in'		  ,'Ctrl +',ZoomIn	,\
  es_ES,'Zoom out'		  ,'Ctrl -',ZoomOut	,\
  es_ES,'-','',,\
  es_ES,'N˙meros en lÌneas'	,'',LineNumbers	,\
  es_ES,'SelecciÛn segura'		,'',SecureSel	,\
  es_ES,'ParÈntesis autom·ticos'	,'',AutoBrackets,\
  es_ES,'IdentaciÛn autom·tica'	,'',AutoIndents	,\
  es_ES,'Llenado Ûptimo al guardar','',OptimalFill	,\
  es_ES,'-','',,\
  es_ES,'Apariencia...'		,'',Appearance,\
\
  tr_TR,'Yakçnlaütçr'	,'Ctrl +',ZoomIn	,\
  tr_TR,'Uzaklaütçr'	,'Ctrl -',ZoomOut	,\
  tr_TR,'-','',,\
  tr_TR,'Satçr numaralarç'	,'',LineNumbers,\
  tr_TR,'GÅvenli seáim'		,'',SecureSel	,\
  tr_TR,'Otomatik parantezler','' ,AutoBrackets,\
  tr_TR,'Otomatik girinti'	,'',AutoIndents,\
  tr_TR,'En iyi doldurma'	,'',OptimalFill,\
  tr_TR,'-','',,\
  tr_TR,'GîrÅnÅm...'		,'',Appearance,

lsz s_defname,\
  ru_RU,<'Å•ßÎ¨Ô≠≠Î©',0>,\
  en_US,<'Untitled',0>,\
  it_IT,<'Senza titolo',0>,\
  et_EE,<'Nimetu',0>,\
  es_ES,<'Sin tÌtulo',0>,\
  tr_TR,<'Adsçz',0>

lsz s_modified,\
  ru_RU,'àß¨•≠•≠Æ',\
  en_US,'Modified',\
  it_IT,'Modificato',\
  et_EE,'Muudetud',\
  es_ES,'Modificado',\
  tr_TR,'Deßiüti'

lsz s_2filename,\
  ru_RU,'à¨Ô ‰†©´†:',\
  en_US,'Filename:',\
  en_US,'Nome del file:',\
  et_EE,'Faili nimi:',\
  es_ES,'Nombre de archivo:',\
  tr_TR,'Dosya adç:'

lsz s_2open,\
  ru_RU,'é‚™‡Î‚Ï',\
  en_US,'Open',\
  it_IT,'Aperto',\
  et_EE,'Ava',\
  es_ES,'Abrir',\
  tr_TR,'Aá'

lsz s_2save,\
  ru_RU,'ëÆÂ‡†≠®‚Ï',\
  en_US,'Save',\
  it_IT,'Salva',\
  et_EE,'Salvesta',\
  es_ES,'Guardar',\
  tr_TR,'Kaydet'

lsz s_2save_no,\
  ru_RU,'ç•‚',\
  en_US,'No',\
  it_IT,'No',\
  et_EE,'Ei',\
  es_ES,'No',\
  tr_TR,'Hayçr'

lsz s_2find,\
  ru_RU,'ç†©‚®',\
  en_US,'Find',\
  it_IT,'Trova',\
  et_EE,'Leia',\
  es_ES,'Buscar',\
  tr_TR,'Bul'
db ':'

lsz s_2replace,\
  ru_RU,'á†¨•≠®‚Ï',\
  en_US,'Replace',\
  it_IT,'Sostituire',\
  et_EE,'Asenda',\
  es_ES,'Reemplazar',\
  tr_TR,'Deßiütir'
db ':'

lsz s_2cancel,\
  ru_RU,'é‚¨•≠†',\
  en_US,'Cancel',\
  it_IT,'Annulla',\
  et_EE,'T¸hista',\
  es_ES,'Cancelar',\
  tr_TR,'òptal'

lsz s_color,\
  ru_RU,'ñ¢•‚: 0x',\
  en_US,'Color: 0x',\
  it_IT,'Colore: 0x',\
  et_EE,'V‰rv: 0x',\
  es_ES,'Color: 0x',\
  tr_TR,'Renk: 0x'

lsz s_tabpos,\
  ru_RU,'ê†·ØÆ´Æ¶•≠®• ß†™´†§Æ™',\
  en_US,'Tabs placement',\
  it_IT,'Posizionamento delle schede',\
  et_EE,'Saki asetus',\
  es_ES,'Lugar de tabulador',\
  tr_TR,'Sekme konumu'

lsz s_enter_filename,\
  ru_RU,<'Ç¢•§®‚• ®¨Ô ‰†©´†',0>,\
  en_US,<'Enter filename',0>,\
  it_IT,<'Inserisci il nome del file',0>,\
  et_EE,<'Sisesta faili nimi',0>,\
  es_ES,<'Ingresa el nombre del archivo',0>,\
  tr_TR,<'Dosya adçnç girin',0>

lsz s_ask_save,\
  ru_RU,<'Ü•´†•‚• ·ÆÂ‡†≠®‚Ï?',0>,\
  en_US,<'Would you like to save?',0>,\
  it_IT,<'Vorresti salvare?',0>,\
  et_EE,<'Kas soovite salvestada?',0>,\
  es_ES,<'øQuieres guardar?',0>,\
  tr_TR,<'Kaydetmek ister misiniz?',0>

lsz s_enter_text_to_find,\
  ru_RU,<'Ç¢•§®‚• ‚•™·‚ §´Ô ØÆ®·™†',0>,\
  en_US,<'Enter text to find',0>,\
  it_IT,<'Inserisci il testo per trovare',0>,\
  et_EE,<'Sisesta otsitav tekst',0>,\
  es_ES,<'Ingresa el texto a buscar',0>,\
  tr_TR,<'Aranacak metni girin',0>

lsz s_enter_text_to_replace,\
  ru_RU,<'Ç¢•§®‚• ‚•™·‚ §´Ô ß†¨•≠Î',0>,\
  en_US,<'Enter text to replace',0>,\
  it_IT,<'Inserisci il testo da sostituire',0>,\
  et_EE,<'Sisesta asendatav tekst',0>,\
  es_ES,<'Ingresa el texto a reemplazar',0>,\
  tr_TR,<'Deßiütirilecek metni girin',0>

lsz s_text_not_found,\
  ru_RU,<'ÑÆ·‚®£≠„‚ ™Æ≠•Ê ‰†©´†, ‚•™·‚ ≠• ≠†©§•≠',0>,\
  en_US,<'Reached end of file, text not found',0>,\
  it_IT,<'Raggiunta la fine del file, testo non trovato',0>,\
  et_EE,<'Faili lıpp, teksti ei leitud',0>,\
  es_ES,<'Se llegÛ al final del archivo, texto no encontrado',0>,\
  tr_TR,<'Dosya sonuna ulaüçldç, metin bulunamadç',0>

lszc s_fs_error,b,\
  ru_RU,<'éØ•‡†Ê®Ô ß†¢•‡Ë•≠† „·Ø•Ë≠Æ (0)',0>,\
  ru_RU,<'',0>,\
  ru_RU,<'î„≠™Ê®Ô ≠• ØÆ§§•‡¶®¢†•‚·Ô §´Ô §†≠≠Æ© ‰†©´Æ¢Æ© ·®·‚•¨Î (2)',0>,\
  ru_RU,<'ç•®ß¢•·‚≠†Ô ‰†©´Æ¢†Ô ·®·‚•¨† (3)',0>,\
  ru_RU,<'',0>,\
  ru_RU,<'ç•¢Æß¨Æ¶≠Æ Æ‚™‡Î‚Ï ‰†©´ (5)',0>,\
  ru_RU,<'éØ•‡†Ê®Ô ß†¢•‡Ë•≠† „·Ø•Ë≠Æ (6)',0>,\
  ru_RU,<'Ä§‡•· ≠†ÂÆ§®‚·Ô ß† £‡†≠®Ê†¨® Ø†¨Ô‚® Ø‡Æ£‡†¨¨Î (7)',0>,\
  ru_RU,<'ç† §®·™• ≠•‚ ·¢Æ°Æ§≠Æ£Æ ¨•·‚† (8)',0>,\
  ru_RU,<'í†°´®Ê† FAT „≠®Á‚Æ¶•≠† (9)',0>,\
  ru_RU,<'ÑÆ·‚„Ø ß†Ø‡•ÈÒ≠ (10)',0>,\
  ru_RU,<'éË®°™† „·‚‡Æ©·‚¢† (11)',0>,\
\
  en_US,<'Operation executed successfully (0)',0>,\
  en_US,<'',0>,\
  en_US,<'Function is not supported for the given filesystem (2)',0>,\
  en_US,<'Unknown filesystem (3)',0>,\
  en_US,<'',0>,\
  en_US,<'Unable to open file (5)',0>,\
  en_US,<'Operation executed successfully (6)',0>,\
  en_US,<'Pointer lies outside of application memory (7)',0>,\
  en_US,<'Disk is full (8)',0>,\
  en_US,<'FAT table is destroyed (9)',0>,\
  en_US,<'Access denied (10)',0>,\
  en_US,<'Device error (11)',0>,\
\
  it_IT,<'Operazione eseguita correttamente (0)',0>,\
  it_IT,<'',0>,\
  it_IT,<'La funzione non e supportata per il file system specificato (2)', 0>, \
  it_IT,<'Unknown filesystem (3)',0>,\
  it_IT,<'',0>,\
  it_IT,<'Impossibile aprire il file (5)',0>,\
  it_IT,<'Operazione eseguita correttamente (6)',0>,\
  it_IT,<'Il puntatore si trova al di fuori della memoria dell',96,'applicazione (7)', 0>, \
  it_IT,<'Il disco e pieno (8)',0>,\
  it_IT,<'La tabella FAT e distrutta (9)',0>,\
  it_IT,<'Accesso negato (10)',0>,\
  it_IT,<'Errore dispositivo (11)',0>,\
\
  et_EE,<'Operatsioon k‰ivitati edukalt (0)',0>,\
  et_EE,<'',0>,\
  et_EE,<'Failis¸steem ei toeta funktsiooni (2)',0>,\
  et_EE,<'Tundmatu failis¸steem (3)',0>,\
  et_EE,<'',0>,\
  et_EE,<'Faili ei suudetud avada (5)',0>,\
  et_EE,<'Operatsioon k‰ivitatud edukalt (6)',0>,\
  et_EE,<'Viit on v‰ljaspool programmi m‰lu (7)',0>,\
  et_EE,<'Ketas t‰is (8)',0>,\
  et_EE,<'FAT tabel h‰vitatud (9)',0>,\
  et_EE,<'Juurdep‰‰s keelatud (10)',0>,\
  et_EE,<'Seadme viga (11)',0>,\
\
  es_ES,<'OperaciÛn ejecutada correctamente (0)',0>,\
  es_ES,<'',0>,\
  es_ES,<'La funciÛn no est· soportada por el sistema de archivos dado (2)',0>,\
  es_ES,<'Sistema de archivos desconocido (3)',0>,\
  es_ES,<'',0>,\
  es_ES,<'No es posible abrir el archivo (5)',0>,\
  es_ES,<'OperaciÛn ejecutada correctamente (6)',0>,\
  es_ES,<'El puntero est· fuera de la memoria de la aplicaciÛn (7)',0>,\
  es_ES,<'El disco est· lleno (8)',0>,\
  es_ES,<'La tabla FAT est· destruida (9)',0>,\
  es_ES,<'Acceso denegado (10)',0>,\
  es_ES,<'Error de dispositivo (11)',0>,\
\
  tr_TR,<'òülem baüarçyla tamamlandç (0)',0>,\
  tr_TR,<'',0>,\
  tr_TR,<'Bu iülev dosya sistemi tarafçndan desteklenmiyor (2)',0>,\
  tr_TR,<'Bilinmeyen dosya sistemi (3)',0>,\
  tr_TR,<'',0>,\
  tr_TR,<'Dosya aáçlamadç (5)',0>,\
  tr_TR,<'òülem baüarçyla tamamlandç (6)',0>,\
  tr_TR,<'òüaretái uygulama belleßinin dçüçnda (7)',0>,\
  tr_TR,<'Disk dolu (8)',0>,\
  tr_TR,<'FAT tablosu bozuldu (9)',0>,\
  tr_TR,<'Eriüim reddedildi (10)',0>,\
  tr_TR,<'Aygçt hatasç (11)',0>

lszc s_appearance,b,\
  ru_RU,'í•™·‚',\
  ru_RU,'îÆ≠',\
  ru_RU,'í•™·‚ ¢Î§•´•≠®Ô',\
  ru_RU,'îÆ≠ ¢Î§•´•≠®Ô',\
  ru_RU,'ë®¨¢Æ´Î',\
  ru_RU,'ó®·´†',\
  ru_RU,'ë‚‡Æ™®',\
  ru_RU,'äÆ¨¨•≠‚†‡®®',\
  ru_RU,'àß¨•≠Ò≠Î• ·‚‡Æ™®',\
  ru_RU,'ëÆÂ‡†≠Ò≠≠Î• ·‚‡Æ™®',\
\
  en_US,'Text',\
  en_US,'Background',\
  en_US,'Selection text',\
  en_US,'Selection background',\
  en_US,'Symbols',\
  en_US,'Numbers',\
  en_US,'Strings',\
  en_US,'Comments',\
  en_US,'Modified lines',\
  en_US,'Saved lines',\
\
  it_IT,'Testo',\
  it_IT,'Sfondo',\
  it_IT,'Testo di selezione',\
  it_IT,'Sfondo di selezione',\
  it_IT,'Simboli',\
  it_IT,'Numeri',\
  it_IT,'Stringhe',\
  it_IT,'Commenti',\
  it_IT,'Linee modificate',\
  it_IT,'Linee salvate',\
\
  et_EE,'Tekst',\
  et_EE,'Taust',\
  et_EE,'Valitud tekst',\
  et_EE,'Valitud taust',\
  et_EE,'S¸mbolid',\
  et_EE,'Numbrid',\
  et_EE,'Stringid',\
  et_EE,'Kommentaarid',\
  et_EE,'Muudetud read',\
  et_EE,'Salvestatud read',\
\
  es_ES,'Texto',\
  es_ES,'Fondo',\
  es_ES,'Texto de selecciÛn',\
  es_ES,'Fondo de selecciÛn',\
  es_ES,'SÌmbolos',\
  es_ES,'N˙meros',\
  es_ES,'Cadenas',\
  es_ES,'Comentarios',\
  es_ES,'LÌneas modificadas',\
  es_ES,'LÌneas guardadas',\
\
  tr_TR,'Metin',\
  tr_TR,'Arka plan',\
  tr_TR,'Seáim metni',\
  tr_TR,'Seáim arka planç',\
  tr_TR,'Semboller',\
  tr_TR,'Sayçlar',\
  tr_TR,'Dizgeler',\
  tr_TR,'Yorumlar',\
  tr_TR,'Deßiüen satçrlar',\
  tr_TR,'Kaydedilen satçrlar'

lsz sysfuncs_filename,\
  ru_RU,<'SYSFUNCR.TXT',0>,\
  en_US,<'SYSFUNCS.TXT',0>,\
  it_IT,<'SYSFUNCS.TXT',0>,\
  et_EE,<'SYSFUNCET.TXT',0>,\
  es_ES,<'SYSFUNCS.TXT',0>,\
  tr_TR,<'SYSFUNCS.TXT',0>

sz s_example,'/sys/example.asm'
sz s_still  ,'still'
