PRJ=de0_nano_soc

QPF := $(PRJ).qpf
QSF := $(PRJ).qsys
QSD := $(PRJ)

JIC_FILE		:= $(PRJ).jic
COF_FILE		:= $(PRJ).cof
QIP_FILE  		:= $(QSD)/synthesis/$(PRJ).qip
SOF_FILE  		:= $(PRJ).sof
SOPC_FILE 		:= $(PRJ).sopcinfo
RBF_FILE 		:= $(PRJ).rbf
H_DIR 			:= qsys_headers
CDF_FILE 		:= $(PRJ).cdf   

CMD_MKDIR := mkdir -p

SRC = ${PRJ}_top.v

.PHONY: all
all: rbf quartus_generate headers jic

.PHONY: rbf
rbf: $(RBF_FILE)

.PHONY: jic
jic: $(JIC_FILE)

.PHONY: quartus_edit
quartus_edit:
	quartus $(QPF) &

.PHONY: qsys_edit
qsys_edit:
	qsys-edit $(QSF) &

.PHONY: qsys_generate
qsys_generate: $(QIP_FILE)

.PHONY: quartus_generate
quartus_generate:  $(SOF_FILE)

.PHONY: headers
headers: $(H_DIR)/$(PRJ).h

.PHONY: programm
programm: $(SOF_FILE) $(CDF_FILE)
	quartus_pgm $(CDF_FILE)

$(RBF_FILE): $(SOF_FILE)
	quartus_cpf -c $(SOF_FILE) $(RBF_FILE)

$(H_DIR)/$(PRJ).h: $(SOPC_FILE)
	$(CMD_MKDIR) $(H_DIR)
	sopc-create-header-files $(SOPC_FILE) --output-dir $(H_DIR)

$(QIP_FILE): $(QSF)
	qsys-generate $(QSF) --synthesis=VERILOG --output-directory=$(QSD)

.PHONY: $(SOPC_FILE) 
$(SOPC_FILE): $(QIP_FILE)


$(SOF_FILE): $(QIP_FILE) $(SRC)
	quartus_sh --flow compile  $(QPF)

$(JIC_FILE): $(COF_FILE) $(SOF_FILE)
	quartus_cpf -c $(COF_FILE)

clean:
	rm -rf 	db \
			hps_isw_handoff \
			incremental_db \
	        c5_pin_model_dump.txt \
	        hps_sdram_p0_all_pins.txt \
	        hps_sdram_p0_summary.csv \
	        $(PRJ)_assignment_defaults.qdf \
			.qsys_edit \
	  		$(QSD) \
			$(SOF_FILE) \
			$(H_DIR)\
			$(RBF_FILE)\
			$(JIC_FILE) \
			*.rpt \
			*.done \
			*.smsg \
			*.summary \
			*.htm \
			*.sopcinfo \
			*.sdl \
			*.pin \
			*.qws \
			*.sld \
			*.jdi \
			*.map



