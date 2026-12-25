"""Run inside LLM-Viewer. Local model dimensions avoid downloading a model."""
import sys
from types import ModuleType, SimpleNamespace

sys.path.insert(0, '.')
spec = SimpleNamespace(num_attention_heads=32, num_key_value_heads=32,
                       hidden_size=4096, intermediate_size=11008,
                       num_hidden_layers=32, vocab_size=32000)
hf = ModuleType("transformers")
hf.AutoConfig = SimpleNamespace(from_pretrained=lambda *a, **kw: spec)
hf.AutoTokenizer = hf.AutoModelForCausalLM = None
sys.modules["transformers"] = hf
from get_model_graph import get_model_graph

key = ('meta-llama/Llama-2-7b-hf', 'nvidia_A100', None)
opts = dict(seq_length=128, batch_size=1, w_quant="FP16", a_quant="FP16",
            kv_quant="FP16", use_flashattention=False, tp_size=1)
for stage, length in [('prefill', 2), ('chat', 1), ('chat', 2)]:
    result = get_model_graph(*key, dict(opts, stage=stage, gen_length=length))[2]
    print(stage, length, 'weight bytes', int(result[stage]['memory_consumption_weight']),
          'prefill field', int(result['prefill']['memory_consumption_weight']))
print('seven matrices per layer', 2*32*(4*4096**2 + 3*4096*11008))
