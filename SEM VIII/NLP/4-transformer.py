import math
import torch
import torch.nn as nn
from typing import Optional
import torch.nn.functional as F

from rich.console import Console
from rich.pretty import Pretty

console = Console(color_system="truecolor")


# Attention Core
class ScaledDotProductAttention(nn.Module):
    """
    Computes scaled dot-product attention as defined in 'Attention Is All You Need'.

    Inputs:
        query: Query tensor of shape (batch_size, heads, sequence_length_q, d_k)
        key: Key tensor of shape (batch_size, heads, sequence_length_k, d_k)
        value: Value tensor of shape (batch_size, heads, sequence_length_v, d_v)
        mask: Optional mask tensor to prevent attention to certain positions.

    Computation:
        scores  = softmax(query · key^T / sqrt(d_k))
        output  = scores · value
    """

    def __init__(self, d_k: int):
        super().__init__()
        self.scaling_factor = math.sqrt(d_k)

    def forward(
        self, query: torch.Tensor, key: torch.Tensor, value: torch.Tensor, mask: Optional[torch.Tensor] = None
    ) -> torch.Tensor:
        """
        Executes the forward pass for scaled dot-product attention.
        """
        # Calculate attention scores
        attention_scores = torch.matmul(query, key.transpose(-2, -1)) / self.scaling_factor

        # Apply mask if provided (e.g., for padding or causal masking)
        if mask is not None:
            attention_scores = attention_scores.masked_fill(mask == 0, float("-inf"))

        # Convert scores to probabilities
        attention_weights = F.softmax(attention_scores, dim=-1)

        # Return the weighted sum of values
        return torch.matmul(attention_weights, value)


# Multi-Head Attention
class MultiHeadAttention(nn.Module):
    """
    Implements multi-head attention mechanism.

    Allows the model to jointly attend to information from different representation
    subspaces at different positions.
    """

    def __init__(self, d_model: int, num_heads: int):
        super().__init__()
        assert d_model % num_heads == 0, "d_model must be divisible by num_heads"

        self.d_model = d_model
        self.num_heads = num_heads
        self.d_k = d_model // num_heads

        # Linear projections for query, key, and value
        self.query_projection = nn.Linear(d_model, d_model)
        self.key_projection = nn.Linear(d_model, d_model)
        self.value_projection = nn.Linear(d_model, d_model)

        # Final output linear layer
        self.output_projection = nn.Linear(d_model, d_model)

        self.attention_mechanism = ScaledDotProductAttention(self.d_k)

    def forward(
        self, query: torch.Tensor, key: torch.Tensor, value: torch.Tensor, mask: Optional[torch.Tensor] = None
    ) -> torch.Tensor:
        """
        Forward pass for multi-head attention.
        """
        batch_size = query.size(0)

        # 1. Apply linear projections
        query = self.query_projection(query)
        key = self.key_projection(key)
        value = self.value_projection(value)

        # 2. Split into multiple heads and transpose for attention calculation
        # Shape change: (batch, seq_len, d_model) -> (batch, seq_len, heads, d_k) -> (batch, heads, seq_len, d_k)
        def split_into_heads(tensor: torch.Tensor):
            return tensor.view(batch_size, -1, self.num_heads, self.d_k).transpose(1, 2)

        query, key, value = map(split_into_heads, (query, key, value))

        # 3. Apply scaled dot-product attention
        attention_output = self.attention_mechanism(query, key, value, mask)

        # 4. Concatenate heads and apply final linear projection
        # Shape change: (batch, heads, seq_len, d_k) -> (batch, seq_len, heads, d_k) -> (batch, seq_len, d_model)
        attention_output = attention_output.transpose(1, 2).contiguous().view(batch_size, -1, self.d_model)

        return self.output_projection(attention_output)


# Feed Forward Network
class PositionWiseFeedForward(nn.Module):
    """
    Implements the position-wise Feed-Forward Network (FFN).

    Consists of two linear transformations with a ReLU activation in between.
    """

    def __init__(self, d_model: int, d_ff: int):
        super().__init__()
        self.linear1 = nn.Linear(d_model, d_ff)
        self.linear2 = nn.Linear(d_ff, d_model)

    def forward(self, input_tensor: torch.Tensor) -> torch.Tensor:
        """
        Forward pass for the position-wise feed-forward network.
        """
        return self.linear2(F.relu(self.linear1(input_tensor)))


# Positional Encoding
class PositionalEncoding(nn.Module):
    """
    Injects information about the relative or absolute position of the tokens
    in the sequence.
    """

    def __init__(self, d_model: int, max_length: int = 5000):
        super().__init__()

        # Create a matrix of positional encodings
        pe_table = torch.zeros(max_length, d_model)
        position_indices = torch.arange(0, max_length).unsqueeze(1)
        division_term = torch.exp(torch.arange(0, d_model, 2) * (-math.log(10000.0) / d_model))

        # Apply sine to even indices and cosine to odd indices
        pe_table[:, 0::2] = torch.sin(position_indices * division_term)
        pe_table[:, 1::2] = torch.cos(position_indices * division_term)

        # Add a batch dimension (1, max_length, d_model)
        self.register_buffer("pe", pe_table.unsqueeze(0))

    def forward(self, input_embeddings: torch.Tensor) -> torch.Tensor:
        """
        Adds positional encodings to the input embeddings.
        """
        return input_embeddings + self.pe[:, : input_embeddings.size(1)].to(input_embeddings.device)


# Encoder Layer
class EncoderLayer(nn.Module):
    """
    A single layer of the Transformer Encoder.

    Consists of Multi-Head Self-Attention followed by a Position-Wise Feed-Forward network.
    Uses residual connections and layer normalization.
    """

    def __init__(self, d_model: int, num_heads: int, d_ff: int, dropout: float):
        super().__init__()
        self.self_attention = MultiHeadAttention(d_model, num_heads)
        self.feed_forward = PositionWiseFeedForward(d_model, d_ff)

        self.norm_after_attention = nn.LayerNorm(d_model)
        self.norm_after_ff = nn.LayerNorm(d_model)
        self.dropout = nn.Dropout(dropout)

    def forward(self, input_tensor: torch.Tensor, mask: Optional[torch.Tensor]) -> torch.Tensor:
        """
        Forward pass for the encoder layer.
        """
        # Multi-Head Attention sub-layer
        attention_output = self.self_attention(input_tensor, input_tensor, input_tensor, mask)
        input_tensor = self.norm_after_attention(input_tensor + self.dropout(attention_output))

        # Feed-Forward sub-layer
        ff_output = self.feed_forward(input_tensor)
        input_tensor = self.norm_after_ff(input_tensor + self.dropout(ff_output))

        return input_tensor


# Decoder Layer
class DecoderLayer(nn.Module):
    """
    A single layer of the Transformer Decoder.

    Consists of Masked Multi-Head Self-Attention, Multi-Head Encoder-Decoder Attention,
    and a Position-Wise Feed-Forward network.
    """

    def __init__(self, d_model: int, num_heads: int, d_ff: int, dropout: float):
        super().__init__()
        self.masked_self_attention = MultiHeadAttention(d_model, num_heads)
        self.encoder_decoder_attention = MultiHeadAttention(d_model, num_heads)
        self.feed_forward = PositionWiseFeedForward(d_model, d_ff)

        self.norm_after_self_attn = nn.LayerNorm(d_model)
        self.norm_after_enc_dec_attn = nn.LayerNorm(d_model)
        self.norm_after_ff = nn.LayerNorm(d_model)
        self.dropout = nn.Dropout(dropout)

    def forward(
        self,
        input_tensor: torch.Tensor,
        encoder_output: torch.Tensor,
        source_mask: Optional[torch.Tensor],
        target_mask: Optional[torch.Tensor],
    ) -> torch.Tensor:
        """
        Forward pass for the decoder layer.
        """
        # 1. Masked Self-Attention
        self_attn_output = self.masked_self_attention(input_tensor, input_tensor, input_tensor, target_mask)
        input_tensor = self.norm_after_self_attn(input_tensor + self.dropout(self_attn_output))

        # 2. Encoder-Decoder Attention
        enc_dec_attn_output = self.encoder_decoder_attention(input_tensor, encoder_output, encoder_output, source_mask)
        input_tensor = self.norm_after_enc_dec_attn(input_tensor + self.dropout(enc_dec_attn_output))

        # 3. Feed-Forward
        ff_output = self.feed_forward(input_tensor)
        input_tensor = self.norm_after_ff(input_tensor + self.dropout(ff_output))

        return input_tensor


# Encoder
class Encoder(nn.Module):
    """
    Transformer Encoder consisting of a stack of N encoder layers.
    """

    def __init__(self, vocab_size: int, d_model: int, num_layers: int, num_heads: int, d_ff: int, dropout: float):
        super().__init__()
        self.token_embedding = nn.Embedding(vocab_size, d_model)
        self.positional_encoding = PositionalEncoding(d_model)

        self.encoder_blocks = nn.ModuleList(
            [EncoderLayer(d_model, num_heads, d_ff, dropout) for _ in range(num_layers)]
        )

    def forward(self, input_indices: torch.Tensor, mask: Optional[torch.Tensor]) -> torch.Tensor:
        """
        Forward pass for the encoder.
        """
        x = self.positional_encoding(self.token_embedding(input_indices))
        for block in self.encoder_blocks:
            x = block(x, mask)
        return x


# Decoder
class Decoder(nn.Module):
    """
    Transformer Decoder consisting of a stack of N decoder layers followed by a linear layer.
    """

    def __init__(self, vocab_size: int, d_model: int, num_layers: int, num_heads: int, d_ff: int, dropout: float):
        super().__init__()
        self.token_embedding = nn.Embedding(vocab_size, d_model)
        self.positional_encoding = PositionalEncoding(d_model)

        self.decoder_blocks = nn.ModuleList(
            [DecoderLayer(d_model, num_heads, d_ff, dropout) for _ in range(num_layers)]
        )

        self.output_projection = nn.Linear(d_model, vocab_size)

    def forward(
        self,
        target_indices: torch.Tensor,
        encoder_output: torch.Tensor,
        src_mask: Optional[torch.Tensor],
        tgt_mask: Optional[torch.Tensor],
    ) -> torch.Tensor:
        """
        Forward pass for the decoder.
        """
        x = self.positional_encoding(self.token_embedding(target_indices))
        for block in self.decoder_blocks:
            x = block(x, encoder_output, src_mask, tgt_mask)
        return self.output_projection(x)


# Transformer
class Transformer(nn.Module):
    """
    The full Transformer architecture.
    """

    def __init__(
        self,
        src_vocab_size: int,
        tgt_vocab_size: int,
        d_model: int = 512,
        num_layers: int = 6,
        num_heads: int = 8,
        d_ff: int = 2048,
        dropout: float = 0.1,
    ):
        super().__init__()
        self.encoder = Encoder(src_vocab_size, d_model, num_layers, num_heads, d_ff, dropout)
        self.decoder = Decoder(tgt_vocab_size, d_model, num_layers, num_heads, d_ff, dropout)

    def forward(
        self,
        source_indices: torch.Tensor,
        target_indices: torch.Tensor,
        src_mask: Optional[torch.Tensor] = None,
        tgt_mask: Optional[torch.Tensor] = None,
    ) -> torch.Tensor:
        """
        Forward pass for the entire Transformer model.
        """
        encoder_output = self.encoder(source_indices, src_mask)
        decoder_output = self.decoder(target_indices, encoder_output, src_mask, tgt_mask)
        return decoder_output


# Mask Utilities
def create_padding_mask(sequence: torch.Tensor, pad_idx: int = 0) -> torch.Tensor:
    """
    Creates a mask for padding tokens in the sequence.
    """
    return (sequence != pad_idx).unsqueeze(1).unsqueeze(2)


def create_causal_mask(size: int) -> torch.Tensor:
    """
    Creates a causal (look-ahead) mask to prevent attention to future tokens.
    """
    return torch.tril(torch.ones(size, size)).bool()


# Example Usage
if __name__ == "__main__":
    src_vocab_size = 1000
    tgt_vocab_size = 1000

    # Mock input data
    source_seq = torch.randint(0, src_vocab_size, (2, 10))
    target_seq = torch.randint(0, tgt_vocab_size, (2, 10))

    # Initialize the model
    transformer_model = Transformer(src_vocab_size, tgt_vocab_size)

    # Create masks
    source_padding_mask = create_padding_mask(source_seq)
    target_causal_mask = create_causal_mask(target_seq.size(1))

    # Run forward pass
    output_logits = transformer_model(source_seq, target_seq, source_padding_mask, target_causal_mask)

    # Print model structure
    console.print("\nTransformer Architecture:\n")
    console.print(transformer_model)
    console.print_json(data={"Transformer Shape": output_logits.shape})
