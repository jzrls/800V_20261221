################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
source/%.obj: ../source/%.asm $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler: "$<"'
	"C:/ti/ccs1010/ccs/tools/compiler/ti-cgt-c2000_20.2.1.LTS/bin/cl2000" -v28 -ml -mt --float_support=fpu32 --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/ASW" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW/Algorithm" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW/BSP" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/MotorCtrl" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/lib" --include_path="C:/ti/ccs1010/ccs/tools/compiler/ti-cgt-c2000_20.2.1.LTS/include" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --abi=coffabi --preproc_with_compile --preproc_dependency="source/$(basename $(<F)).d_raw" --obj_directory="source" $(GEN_OPTS__FLAG) "$<"
	@echo ' '

source/%.obj: ../source/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler: "$<"'
	"C:/ti/ccs1010/ccs/tools/compiler/ti-cgt-c2000_20.2.1.LTS/bin/cl2000" -v28 -ml -mt --float_support=fpu32 --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/ASW" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW/Algorithm" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/BSW/BSP" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/MotorCtrl" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/lib" --include_path="C:/ti/ccs1010/ccs/tools/compiler/ti-cgt-c2000_20.2.1.LTS/include" --include_path="E:/WXL/800V/20261210/WS/800V-V2-0-A-20261219-NOSensor/include" --advice:performance=all -g --diag_warning=225 --diag_wrap=off --display_error_number --abi=coffabi --preproc_with_compile --preproc_dependency="source/$(basename $(<F)).d_raw" --obj_directory="source" $(GEN_OPTS__FLAG) "$<"
	@echo ' '


