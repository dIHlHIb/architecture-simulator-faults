"""Run with the llm-analysis checkout as the working directory."""
import sys
import types
import logging

sys.path.insert(0, '.')
sys.modules['fire'] = types.ModuleType('fire')  # CLI unused
logging.disable(logging.WARNING)
from llm_analysis.analysis import LLMAnalysis
from llm_analysis.config import (ModelConfig, DtypeConfig, ParallelismConfig,
                                 get_gpu_config_by_name)

for k in (1, 2):
    cfg = ModelConfig(name="eight", num_layers=32, n_head=32, hidden_dim=4096,
                      vocab_size=32000, num_key_value_heads=8, ffn_embed_dim=14336,
                      moe_num_experts=8, moe_top_k=k, mlp_gated_linear_units=True)
    model = LLMAnalysis(cfg, get_gpu_config_by_name("a100-sxm-80gb"),
                        DtypeConfig(), ParallelismConfig())
    actual = model.get_num_flops_fwd_per_layer_mlp(1, 1)
    print('top', k, 'reported', int(actual), 'matrix FLOPs', k*3*4096*14336*2)
